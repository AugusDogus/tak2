// The group that enemies with the same iGroupID form: its members, their states, and the four attack points around the avatar.
#define OWNS_800D804C
#include "game/functions.h"
#include "game/array.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/floater.h"
#include "game/model.h"
#include "game/query.h"
#include "game/script.h"
#include "math/geom.h"

// Place of an enemy in its group.
struct EnemyGroupMember {
    GP(CEnemy) enemy;
    S32 state;                      // 0x04, copies of the members of the enemy
    S32 statePhase;                 // 0x08
    S32 nextState;                  // 0x0C, state that it gets at the time `until`, -1 for none
    F32 since;                      // 0x10, game time at which the state began
    F32 until;                      // 0x14, -1 for none
};
SIZE_CHECK(EnemyGroupMember, 0x18);

const int kAttackPoints = 4;

struct EnemyGroup {
    S32 id;                         // CEnemy::groupId
    Array<EnemyGroupMember> members;    // 0x04
    Vec3f attackPoints[kAttackPoints];  // 0x1C, 2 units from the avatar: -z, +z, -x, +x
    GP(CEnemy) attackers[kAttackPoints];    // 0x4C, the enemy that has reserved the point
    Vec3f positionSum;              // 0x5C, of the members when they joined
    S32 unk_68;                     // starts at 1
    F32 updateTime;                 // 0x6C, game time of the last update
    char unk_70[0x5490];
};
SIZE_CHECK(EnemyGroup, 0x5500);
OFFSET_CHECK(EnemyGroup, attackPoints, 0x1C);
OFFSET_CHECK(EnemyGroup, attackers, 0x4C);
OFFSET_CHECK(EnemyGroup, updateTime, 0x6C);

extern "C" {
extern Array<GP(EnemyGroup)> gEnemyGroups;  // all groups
extern S32 lbl_80405F88;                    // random seed

void EnemyGroup__OnMemberChanged(EnemyGroup* self, int member);
int EnemyGroup__IsAttackPointTakenInAny(int point);
int EnemyGroup__IsAttackPointTaken(EnemyGroup* self, int point);
}

static inline void SubZ(Vec3f& v, float d) { v.z -= d; }
static inline void CopyTo(Vec3f& to, const Vec3f& v) { to.x = v.x; to.y = v.y; to.z = v.z; }
static inline void AddTo(Vec3f& to, const Vec3f& v) { to.x += v.x; to.y += v.y; to.z += v.z; }
static inline const Vec3f& Position(const CEnemy* enemy) { return enemy->CActor::pos; }

// Line query of EnemyGroup__ReserveAttackPoint: CQueryLine, RayShape and CCollisionMgr::Find with the vtable pointers as plain members.
// The classes of game/query.h give other code in its loop.
extern "C" {
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B70[], lbl_80344E68[], lbl_80344E50[];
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
struct LineQueryShape {
    char* vtable;
    LineRay* shape;
    LineQueryShape() { vtable = lbl_80344E68; shape = 0; }
    void SetShape(LineRay* s) { shape = s; }
};
struct LineQueryMark {
    PooledObject* node;
    PoolMark* prev;
    PoolMark* next;
    S32 top, last;
    LineQueryMark() { node = 0; prev = 0; next = 0; top = 0; last = -1; }
};
struct LineQueryHead : LineQueryEntity {
    LineQueryHead(const TypeId& id) : LineQueryEntity(id) { vtable = CQuery__vtable; }
};
struct LineQueryBase : LineQueryHead {
    S32 ownShape;
    LineQueryShape single;
    IgnoreList* ignored;
    S32 ownsIgnored;
    LineQueryMark mark;

    LineQueryBase(const TypeId& id) : LineQueryHead(id)
    {
        category |= kLayer20000000;
        ignored = 0;
        ownsIgnored = 0;
        selectShape = 1;
        ignoreActor = 0;
        ownShape = 0;
    }
    int IgnoresNone() const { return ignored == 0; }
    void ApplyIgnored()
    {
        if (IgnoresNone()) {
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
    LineQueryTyped(const TypeId& id) : LineQueryBase(id) { vtable = lbl_80384B70; }
};
struct LineQuery : LineQueryTyped {
    LineRay ray;

    LineQuery(const TypeId& id = kClass_64000000[0]) : LineQueryTyped(id)
    {
        selectShape = 0;
        ownShape = 1;
        shape = &ray;
        single.SetShape(&ray);
        ApplyIgnored();
    }
    LineRay& GetRay() { return ray; }
    ~LineQuery();       // CastQuery__dtor_a
};
SIZE_CHECK(LineQuery, 0x90);
struct LineQueryResult {
    MarkPool* pool;
    S32 prev, self, end;
    char* vtable;
    Contact* items;

    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, MarkPool* p) throw() { return p->Alloc(n); }
    LineQueryResult(MarkPool* p) { pool = p; vtable = lbl_80344E50; items = 0; }
    int IsEmpty() const { return items == 0; }
};
SIZE_CHECK(LineQueryResult, 0x18);
static inline LineQueryResult* NewResult(MarkPool* p)
{
    if (p) return new (p) LineQueryResult(p);
    return new LineQueryResult(p);
}
static inline LineQueryResult* Find(CCollisionMgr* world, LineQuery* query)
{
    MarkPool* p = &world->pool;
    LineQueryResult* n = NewResult(p);
    if (!n) return 0;
    world->Cast((PooledListChunk*)n, p, (CStageEntity*)query);
    if (n->IsEmpty()) {
        PoolDelete((PooledObject*)n);
        n = 0;
    }
    return n;
}
// RayHit of game/query.h with an unsigned material, and the colour behind one more reference: the loop needs both.
struct LineHit {
    CStageEntity* entity;
    CActor* actor;                  // 0x04: the entity if it is an actor with a surface, else 0
    Vec3f pos;                      // 0x08
    Vec3f normal;                   // 0x14
    U16 material;                   // 0x20: 0xFFFF: none
    U8 surface;                     // 0x22: surface type, 0xFF: none
    F32 t;                          // 0x24
    CollisionPair* pair;            // 0x28
    Contact* contact;               // 0x2C
    S32 hasColor;                   // 0x30
    F32 shade;                      // 0x34
    Vec3f color;                    // 0x38

    LineHit() { actor = 0; }
    Vec3f& Color() { return color; }
    Vec3f& Normal() { return normal; }
    // RayMeshPair::Best with two returns.
    static TriangleHit* Best(RayMeshPair* p)
    {
        if (!p->best.triangle) return 0;
        return &p->best;
    }
    static Contact* FindContact(const LineQueryResult* list, const LineRay& ray)
    {
        for (Contact* c = list->items; c; c = c->next)
            for (Touch* t = c->touches; t; t = t->next)
                if (t->pair == ray.hit) return c;
        return 0;
    }
    int Fill(LineRay& ray, LineQueryResult* list)
    {
        if (!list) { actor = 0; return 0; }
        U32 mode = ray.flags.v & kRayModeMask;
        if (mode == kRayAny) {
            int any = 1;
            actor = 0;
            if (!ray.hit) any = 0;
            return any;
        }
        if (mode == kRayAll) {
            actor = 0;
            return 1;
        }
        if (!ray.hit) { actor = 0; return 0; }
        contact = FindContact(list, ray);
        entity = contact->b;
        t = ray.t;
        pair = ray.hit;
        CollisionPair* p = pair;
        switch (p->kind) {
        case kPairRayMesh: {
            TriangleHit* h = Best((RayMeshPair*)p);
            actor = 0;
            pos = h->pos;
            normal = h->triangle->Normal();
            material = h->triangle->material;
            surface = h->triangle->surface;
            if (h->triangle->HasColor()) {
                hasColor = 1;
                color = h->triangle->Color();
                shade = h->triangle->Shade();
            } else {
                ZeroVec(Self(Color()));
                shade = 0.0f;
                hasColor = 0;
            }
            break;
        }
        case kPairRayObb:
            pos = ((RayObbPair*)p)->pos;
            normal = ((RayObbPair*)p)->normal;
            if (IsType(entity, kClass_40000000)) {
                StaticBox* box = (StaticBox*)(ObbShape*)((RayObbPair*)p)->box;
                actor = 0;
                material = box->material;
                surface = box->surface;
            } else if (IsType(entity, kClass_Protagonist)) {
                actor = (CActor*)(CStageEntity*)entity;
                material = 0xffff;
                ActorInterface* a = (ActorInterface*)(CollisionInterface*)actor->collision;
                if (!a) surface = 0xff;
                else surface = a->ActorInterface_v11(pos, -Normal(), -1);
            } else {
                actor = 0;
                material = 0xffff;
                surface = 0xff;
            }
            break;
        case kPairRayAabb:
            pos = ((RayAabbPair*)p)->pos;
            normal = ((RayAabbPair*)p)->normal;
            actor = 0;
            material = 0xffff;
            surface = 0xff;
            break;
        }
        return 1;
    }
};
SIZE_CHECK(LineHit, 0x44);
static inline int Cast(LineQuery& query, LineHit& hit)
{
    return hit.Fill(query.GetRay().Ref(), Find(gCollision, &query));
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
    Vec3f from = origin;
    CActor* avatar = (CActor*)FindNearestAvatar(&from);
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
    for (int i = 0; i < kAttackPoints; i++) {
        if (self->attackers[i] == enemy) {
            if (!check) return 1;
            Segment line;
            LineQuery query;
            LineHit hit;
            line.a = enemy->CActor::pos;
            line.b = self->attackPoints[i];
            AddY(line.a, 0.25f);
            line.b.y += 0.25f;
            query.ray.SetSegment(line.a, line.b);
            query.excludeMask = kLayer02000000;
            int found = Cast(query, hit);
            if (!found) {
                line.a = self->attackPoints[i];
                AddY(line.a, 1.0f);
                line.b.y -= 1.5f;
                query.ray.SetSegment(line.a, line.b);
                query.excludeMask = kLayerNone;
                found = Cast(query, hit);
                if (found) return 1;
            }
            self->attackers[i] = 0;
        } else if (!self->attackers[i] && !EnemyGroup__IsAttackPointTakenInAny(i)) {
            if (!check) {
                best = LenSq(enemy->CActor::pos - self->attackPoints[i]);
                point = i;
            } else if (LenSq(enemy->CActor::pos - self->attackPoints[i]) < best) {
                Segment line;
                LineQuery query;
                LineHit hit;
                line.a = enemy->CActor::pos;
                line.b = self->attackPoints[i];
                AddY(line.a, 0.25f);
                line.b.y += 0.25f;
                query.ray.SetSegment(line.a, line.b);
                query.excludeMask = kLayer02000000;
                int found = Cast(query, hit);
                if (!found) {
                    line.a = self->attackPoints[i];
                    AddY(line.a, 1.0f);
                    line.b.y -= 1.5f;
                    query.ray.SetSegment(line.a, line.b);
                    query.excludeMask = kLayer02000000;
                    found = Cast(query, hit);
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
    for (int i = 0; i < kAttackPoints; i++) {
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
    for (int i = 0; i < kAttackPoints; i++)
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
        float chance = RandRange(&lbl_80405F88, 0.0f, 100.0f);
        if (best && chance >= 50.0f) continue;
        best = self->members[i].enemy;
    }
    return best;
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
