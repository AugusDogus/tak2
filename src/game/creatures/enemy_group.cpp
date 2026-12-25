// The group that enemies with the same iGroupID form: its members, their states, and the four attack points around the avatar.
#include "game/functions.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/model.h"
#include "game/query.h"
#include "math/geom.h"

static inline void SubZ(Vec3f& v, float d) { v.z -= d; }
static inline void CopyTo(Vec3f& to, const Vec3f& v) { to.x = v.x; to.y = v.y; to.z = v.z; }
static inline void AddTo(Vec3f& to, const Vec3f& v) { to.x += v.x; to.y += v.y; to.z += v.z; }
static inline const Vec3f& Position(const CEnemy* enemy) { return enemy->CActor::pos; }

// Line query of EnemyGroup__ReserveAttackPoint: CQueryLine, RayShape, PooledListChunk and CCollisionMgr::Find with the vtable pointers as
// plain members. With the shared classes the compiler keeps other addresses in registers in the loop.
extern "C" {
extern char CStageEntity__vtable[], CQuery__vtable[], CQueryLine__vtable[], SingleShapeInterface__vtable[], PooledListChunk__vtable[];
}
struct LineRay : CollisionShape {
    Vec3f start, dir;
    Bits flags;
    F32 t0, t1, t;
    CollisionPair* hit;
    S32 active;

    LineRay()
    {
        type = kShapeRay;
        start.Zero();
        dir.Set(1.0f, 0.0f, 0.0f);
        Bits f;
        f.v = 0;
        f.Set2(kRayHitBoth, kRaySideMask);
        f.Set2(kRaySegment, kRayRangeMask);
        f.Set2(kRayAll, kRayModeMask);
        flags = f;
        active = 0;
        t0 = 0.0f;
        t1 = 1.0f;
    }
    // These three only add an inline level, which the loop needs.
    LineRay& Ref() { return *this; }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
    void SetSegment(const Vec3f& a, const Vec3f& b) { Start() = a; Dir() = b - a; }
};
struct LineQueryEntity {
    TypeId type;
    Flags category, includeMask, includeLacking, excludeMask, excludeLacking;
    S32 selectShape;
    CActor* ignoreActor;
    void* shape;
    char* vtable;

    void SetIgnored(CActor* actor, int select) { selectShape = select; ignoreActor = actor; }
    LineQueryEntity(const TypeId& id)
    {
        vtable = CStageEntity__vtable;
        type = id;
        category = kLayerNone;
        includeMask = kLayerAll;
        includeLacking = kLayerNone;
        excludeMask = kLayerNone;
        excludeLacking = kLayerNone;
        SetIgnored(0, 1);
        shape = 0;
    }
};
struct LineQueryHead : LineQueryEntity {
    LineQueryHead(const TypeId& id) : LineQueryEntity(id) { vtable = CQuery__vtable; }
};
struct LineQueryBase : LineQueryHead {
    S32 ownShape;
    SingleShapeInterface single;
    IgnoreList* ignored;
    S32 ownsIgnored;
    PoolMark mark;

    LineQueryBase(const TypeId& id) : LineQueryHead(id)
    {
        category |= kLayerQueries;
        ignored = 0;
        ownsIgnored = 0;
        selectShape = 1;
        ignoreActor = 0;
        ownShape = 0;
    }
    void ApplyIgnored()
    {
        if (ignored == 0) {
            selectShape = 0;
            ignoreActor = 0;
            return;
        }
        int n = ignored->count;
        if (n > 1) {
            selectShape = 1;
        } else {
            selectShape = 0;
            if (n == 1) ignoreActor = ignored->data[0];
            else ignoreActor = 0;
        }
    }
};
struct LineQueryTyped : LineQueryBase {
    LineQueryTyped(const TypeId& id) : LineQueryBase(id) { vtable = CQueryLine__vtable; }
};
struct EnemyLineQuery : LineQueryTyped {
    LineRay ray;

    EnemyLineQuery(const TypeId& id = kClass_QueryLine[0]) : LineQueryTyped(id)
    {
        selectShape = 0;
        ownShape = 1;
        shape = &ray;
        single.SetShape(&ray);
        ApplyIgnored();
    }
    LineRay& GetRay() { return ray; }
    ~EnemyLineQuery();       // CQueryLine__dtor
};
SIZE_CHECK(EnemyLineQuery, 0x90);
struct LineQueryResult {
    MarkPool* pool;
    S32 prev, self, end;
    char* vtable;
    Contact* items;

    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, MarkPool* p) throw() { return p->Alloc(n); }
    LineQueryResult(MarkPool* p) { pool = p; vtable = PooledListChunk__vtable; items = 0; }
};
SIZE_CHECK(LineQueryResult, 0x18);
static inline LineQueryResult* NewResult(MarkPool* p)
{
    if (p) return new (p) LineQueryResult(p);
    return new LineQueryResult(p);
}
static inline LineQueryResult* Find(CCollisionMgr* world, EnemyLineQuery* query)
{
    MarkPool* p = &world->pool;
    LineQueryResult* n = NewResult(p);
    if (!n) return 0;
    world->Cast((PooledListChunk*)n, p, (CStageEntity*)query);
    if (!n->items) {
        PoolDelete((PooledObject*)n);
        n = 0;
    }
    return n;
}
static inline int Cast_EnemyGroup(EnemyLineQuery& query, RayHit& hit)
{
    return hit.Fill((RayShape&)query.GetRay().Ref(), (PooledListChunk*)Find(gCollision, &query));
}

extern "C" {
// Update, once per frame however many members call it: moves the attack points to the avatar nearest the origin,
// notes the state changes of the members, and gives those whose time has come their next state.
void EnemyGroup__Update(EnemyGroup* self)
{
    if (gTime.prevTime == self->updateTime) return;
    self->updateTime = gTime.prevTime;
    Vec3f origin;
    ZeroVec(origin);
    CActor* avatar = FindNearestAvatar(origin);
    self->attackPoints[0] = avatar->pos;
    self->attackPoints[1] = avatar->pos;
    self->attackPoints[2] = avatar->pos;
    self->attackPoints[3] = avatar->pos;
    SubZ(self->attackPoints[0], 2.0f);
    AddZ(self->attackPoints[1], 2.0f);
    self->attackPoints[2].x -= 2.0f;
    self->attackPoints[3].x += 2.0f;
    for (int i = 0; i < self->members.Count(); i++) {
        EnemyGroupMember& m = self->members[i];
        if (m.enemy->state != m.state) {
            m.state = m.enemy->state;
            m.since = gTime.prevTime;
            m.statePhase = m.enemy->statePhase;
            EnemyGroup__OnMemberChanged(self, i);
        } else if (m.enemy->statePhase != m.statePhase) {
            m.statePhase = m.enemy->statePhase;
            EnemyGroup__OnMemberChanged(self, i);
        } else if (m.nextState != -1 && m.until <= gTime.prevTime) {
            if (m.enemy->state != m.nextState) {
                CEnemy__SetState(m.enemy, m.nextState);
                m.state = m.nextState;
                m.since = gTime.prevTime;
                m.statePhase = m.enemy->statePhase;
                EnemyGroup__OnMemberChanged(self, i);
            } else {
                EnemyGroup__OnMemberChanged(self, i);
            }
            m.until = -1.0f;
            m.nextState = -1;
        }
    }
}

// Called when the state or the phase of a member has changed; empty in this build.
void EnemyGroup__OnMemberChanged(EnemyGroup* self, int member) {}

// Reserves an attack point for an enemy; 0 if there is none for it. With `check` it takes the nearest free point that has a
// clear way at a height of 0.25 and ground below it, and an enemy that already has a point keeps it only if that is still
// so. Without `check` it takes the last free point.
int EnemyGroup__ReserveAttackPoint(EnemyGroup* self, CEnemy* enemy, int check)
{
    float best = 4000.0f;
    int point;
    for (int i = 0; i < EnemyGroup::kNumAttackPoints; i++) {
        if (self->attackers[i] == enemy) {
            if (!check) return 1;
            Segment line;
            EnemyLineQuery query;
            RayHit hit;
            line.a = enemy->CActor::pos;
            line.b = self->attackPoints[i];
            AddY(line.a, 0.25f);
            line.b.y += 0.25f;
            query.ray.SetSegment(line.a, line.b);
            query.excludeMask = kLayer02000000;
            int found = Cast_EnemyGroup(query, hit);
            if (!found) {
                line.a = self->attackPoints[i];
                AddY(line.a, 1.0f);
                line.b.y -= 1.5f;
                query.ray.SetSegment(line.a, line.b);
                query.excludeMask = kLayerNone;
                found = Cast_EnemyGroup(query, hit);
                if (found) return 1;
            }
            self->attackers[i] = 0;
        } else if (!self->attackers[i] && !EnemyGroup__IsAttackPointTakenInAny(i)) {
            if (!check) {
                best = LenSq(enemy->CActor::pos - self->attackPoints[i]);
                point = i;
            } else if (LenSq(enemy->CActor::pos - self->attackPoints[i]) < best) {
                Segment line;
                EnemyLineQuery query;
                RayHit hit;
                line.a = enemy->CActor::pos;
                line.b = self->attackPoints[i];
                AddY(line.a, 0.25f);
                line.b.y += 0.25f;
                query.ray.SetSegment(line.a, line.b);
                query.excludeMask = kLayer02000000;
                int found = Cast_EnemyGroup(query, hit);
                if (!found) {
                    line.a = self->attackPoints[i];
                    AddY(line.a, 1.0f);
                    line.b.y -= 1.5f;
                    query.ray.SetSegment(line.a, line.b);
                    query.excludeMask = kLayer02000000;
                    found = Cast_EnemyGroup(query, hit);
                    if (found) {
                        best = LenSq(enemy->CActor::pos - self->attackPoints[i]);
                        point = i;
                    }
                }
            }
        }
    }
    if (best == 4000.0f) return 0;
    self->attackers[point] = enemy;
    return 1;
}

// Gives the attack point that an enemy has reserved; 0 if it has none.
int EnemyGroup__GetAttackPoint(EnemyGroup* self, CEnemy* enemy, Vec3f* out)
{
    for (int i = 0; i < EnemyGroup::kNumAttackPoints; i++) {
        if (self->attackers[i] == enemy) {
            *out = self->attackPoints[i];
            return 1;
        }
    }
    return 0;
}

// Gives up the attack point of an enemy.
void EnemyGroup__ReleaseAttackPoint(EnemyGroup* self, CEnemy* enemy)
{
    for (int i = 0; i < EnemyGroup::kNumAttackPoints; i++)
        if (self->attackers[i] == enemy) self->attackers[i] = 0;
}

// Whether an attack point is reserved in any of the groups: they all stand around the same avatar.
int EnemyGroup__IsAttackPointTakenInAny(int point)
{
    for (int i = 0; i < gEnemyGroups.count; i++)
        if (EnemyGroup__IsAttackPointTaken(gEnemyGroups[i], point)) return 1;
    return 0;
}

int EnemyGroup__IsAttackPointTaken(EnemyGroup* self, int point) { return self->attackers[point] != 0; }

void EnemyGroup__AddMember(EnemyGroup* self, CEnemy* enemy)
{
    EnemyGroupMember m;
    m.enemy = enemy;
    m.state = enemy->state;
    m.statePhase = enemy->statePhase;
    m.nextState = -1;
    m.since = gTime.prevTime;
    m.until = -1.0f;
    self->members.Add(m);
    if (self->members.count == 1) CopyTo(self->positionSum, enemy->CActor::pos);
    else AddTo(self->positionSum, enemy->CActor::pos);
}

void EnemyGroup__RemoveMember(EnemyGroup* self, CEnemy* enemy)
{
    for (int i = 0; i < self->members.Count(); i++) {
        if (self->members[i].enemy == enemy) {
            self->members.RemoveAt(i);
            return;
        }
    }
}

// Number of members in a state, of one kind or of all kinds (-1).
int EnemyGroup__CountInState(EnemyGroup* self, int state, int kind)
{
    int n = 0;
    for (int i = 0; i < self->members.count; i++) {
        CEnemy* enemy = self->members.data[i].enemy;
        if (enemy->state == state && (kind == -1 || enemy->kind == kind)) n++;
    }
    return n;
}

// Nearest other member in a state, within a squared distance of 4000; 0 if there is none.
CEnemy* EnemyGroup__FindNearestInState(EnemyGroup* self, CEnemy* enemy, int state)
{
    CEnemy* best = 0;
    float bestDistSq = 4000.0f;
    for (int i = 0; i < self->members.Count(); i++) {
        if (self->members[i].state == state && self->members[i].enemy != enemy) {
            if (LenSq(self->members[i].enemy->CActor::pos - Position(enemy)) < bestDistSq) {
                bestDistSq = LenSq(self->members[i].enemy->CActor::pos - Position(enemy));
                best = self->members[i].enemy;
            }
        }
    }
    return best;
}

// Whether the partner of another member has this instance name.
int EnemyGroup__IsPartnerNameTaken(EnemyGroup* self, CEnemy* enemy, const char* name)
{
    for (int i = 0; i < self->members.Count(); i++) {
        CActor* partner = (CActor*)CEnemy__GetPartner(self->members[i].enemy);
        if (self->members[i].enemy != enemy && partner && !strcmp(partner->ts->info->name, name)) return 1;
    }
    return 0;
}

// A random member of a kind, later ones with a higher chance; 0 if there is none.
CEnemy* EnemyGroup__PickRandomOfKind(EnemyGroup* self, int kind)
{
    CEnemy* best = 0;
    for (int i = 0; i < self->members.Count(); i++) {
        if (self->members[i].enemy->kind != kind) continue;
        float chance = RANDOM(0.0f, 100.0f);
        if (best && chance >= 50.0f) continue;
        best = self->members[i].enemy;
    }
    return best;
}

// Not in retail: its linker dropped what nothing calls, but kept the constants. The code is a guess.
void EnemyGroup__Dropped(EnemyGroup* self, Vec3f* out)
{
    *out = self->positionSum * 0.5f;
    out->y = 0.0f;
}

// Sets the state of all members of a kind that are in the state `from`; -1 stands for all kinds and all states.
void EnemyGroup__SetStateOf(EnemyGroup* self, int state, int kind, int from)
{
    for (int i = 0; i < self->members.Count(); i++) {
        if (kind != -1 && self->members[i].enemy->kind != kind) continue;
        if (from != -1 && self->members[i].enemy->state != from) continue;
        CEnemy__SetState(self->members[i].enemy, state);
    }
}
}
