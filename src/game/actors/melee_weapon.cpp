// Melee weapons: their definitions, the blade and box that move with the hand, and what they hit.
#define OWNS_80073EAC
#include "game/functions.h"
#include "math/geom.h"
#include "game/actor.h"
#include "game/collision.h"
#include "game/floater.h"
#include "game/pool.h"
#include "game/query.h"
#include "game/weapons.h"

extern "C" ObbShape* ObbShape_Construct(ObbShape* self, Mtx33* rotation, Vec3f* position, const Vec3f* half) asm("OrientedBox__Construct");

inline void* operator new(unsigned, void* place) throw() { return place; }

static inline MeleeWeaponDef* Def(MeleeWeapon* self) { return (MeleeWeaponDef*)(WeaponDef*)self->def; }

// The four vectors from MeleeWeapon::lastStart on: the blade in the previous frame and now.
struct BladeSpan : Segment {
    ~BladeSpan() {}
};
struct BladeSpans {
    BladeSpan last, now;
};
struct BladeArray {
    BladeSpan spans[2];
};

// Makes the definitions of the weapons that the level uses, 0 if one could not be made.
extern "C" int WeaponRegistry__AddLevelWeapons(WeaponRegistry* self)
{
    return WeaponRegistry__Load(self, (char*)lbl_8039D6F0, lbl_80404F78);
}

MeleeWeaponDef::MeleeWeaponDef()
{
    unk_34 = 0.0f;
    maxCount = -1;
}

MeleeWeaponDef::~MeleeWeaponDef() {}

Weapon* MeleeWeaponDef::Create()
{
    return new (MemAlloc(sizeof(MeleeWeapon), 8)) MeleeWeapon(this);
}

// Copies the vector and returns it by value.
static inline Vec3f Copy(Vec3f& to, const Vec3f& from)
{
    to.Set(from.x, from.y, from.z);
    return to;
}

void MeleeWeaponDef::InitRecord(void* data)
{
    MeleeRecord* source = (MeleeRecord*)data;
    damage = source->damage;
    force = source->force;
    Copy(start, source->start);
    Copy(end, source->end);
    record = source;
}

// Two opposite corners of a box. It is an array, whose construction leaves a loop in the constructor below.
struct BoxCorners {
    Vec3f corner[2];
};

// Makes the box the smallest one around its origin that holds both corners.
static inline void FitBox(MeleeWeapon* self, BoxCorners& corners, ObbShape* box, const Vec3f& lo, const Vec3f& hi)
{
    corners.corner[0] = lo;
    corners.corner[1] = hi;
    {
        Vec3f a = Abs(corners.corner[0]);
        Vec3f b = Abs(corners.corner[1]);
        self->box.box.hi = Max(a, b);
        self->box.box.lo = -self->box.box.hi;
    }
    box->radius = self->box.box.hi.Length();
}

MeleeWeapon::MeleeWeapon(MeleeWeaponDef* def) : Weapon(def)
{
    BoxCorners corners;
    ObbShape* shape = &box;
    ObbShape_Construct(shape, &rotation, &center, 0);
    active = 0;
    ZeroVec(start);
    ZeroVec(end);
    FitBox(this, corners, shape, -(def->size * 0.5f), def->size * 0.5f);
}

// The blades are an array of a class with an empty destructor, which leaves a loop here.
MeleeWeapon::~MeleeWeapon()
{
    ((BladeArray*)&lastStart)->~BladeArray();
}

// The queries of TestHit. They do the same as the classes of game/query.h and game/pool.h; the code of TestHit needs the
// class id copied word by word, the small tests of the pool as functions, and the type of a box set first.

// MarkPool::Free and PoolDelete.
struct ResultPool : MarkPool {
    bool IsLast(const PooledObject* n) const { return n->end == top; }
    bool IsEmpty() const { return last == -1; }
    static bool IsFirst(const PooledObject* n) { return n->prev == -1; }
    void Free(PooledObject* n)
    {
        if (IsLast(n)) {
            last = n->prev;
            if (IsEmpty()) {
                top = 0;
            } else {
                PooledObject* p = (PooledObject*)(base + last);
                top = p->end;
                p->self = top;
            }
        } else {
            ((PooledObject*)(base + n->self))->prev = n->prev;
            if (!IsFirst(n)) ((PooledObject*)(base + n->prev))->self = n->self;
        }
    }
    static void Delete(PooledObject* n)
    {
        if (n->pool) {
            n->~PooledObject();
            ((ResultPool*)n->pool)->Free(n);
        } else {
            delete n;
        }
    }
};

// PoolMark that frees its node there.
struct ResultMark : PoolMark {
    void Release()
    {
        if (node) {
            MarkPool* p = node->pool;
            if (this == p->marks) p->marks = prev;
            prev->next = next;
            if (next) next->prev = prev;
            node->~PooledObject();
            ((ResultPool*)p)->Free(node);
            Clear();
        }
    }
    void Set(MarkPool* p)
    {
        Release();
        Take(p);
    }
};

// The actors that the queries of a hit test do not see, in the pool of the collision world.
struct IgnoredActors {
    IgnoreList* list;

    static IgnoreList* New(MarkPool* pool)
    {
        if (pool) return new (pool) IgnoreList(pool);
        return new IgnoreList(5);
    }
    IgnoredActors() { list = 0; }
    ~IgnoredActors()
    {
        if (list) ResultPool::Delete(list);
        list = 0;
    }
    void Create(MarkPool* pool)
    {
        if (!list) {
            list = New(pool);
            if (list) list->count = 0;
        }
    }
    void Add(CActor* actor)
    {
        if (list) {
            GP(CActor)* slot = list->Alloc(1);
            if (slot) *slot = actor;
        }
    }
};

// CStageEntity.
class HitQueryEntity {
public:
    TypeId type;
    Flags category;
    Flags includeMask;
    Flags includeLacking;
    Flags excludeMask;
    Flags excludeLacking;
    S32 selectShape;
    CActor* ignoreActor;
    void* shape;
    // vtable pointer at 0x30

    HitQueryEntity(const TypeId& id)
    {
        type.value = id.value;
        type.mask = id.mask;
        type.childMask = id.childMask;
        type.childShift = id.childShift;
        category = kLayerNone;
        includeMask = kLayerAll;
        includeLacking = kLayerNone;
        excludeMask = kLayerNone;
        excludeLacking = kLayerNone;
        selectShape = 1;
        ignoreActor = 0;
        shape = 0;
    }
    virtual int StageEntity_v00(StageVolume* out);
};

// CQuery.
class HitQuery : public HitQueryEntity {
public:
    S32 ownShape;                   // 0x34
    SingleShapeInterface single;    // 0x38
    IgnoreList* ignored;            // 0x40
    S32 ownsIgnored;                // 0x44
    ResultMark mark;                // 0x48

    HitQuery(const TypeId& id) : HitQueryEntity(id)
    {
        category |= kLayer20000000;
        ignored = 0;
        ownsIgnored = 0;
        selectShape = 1;
        ignoreActor = 0;
        ownShape = 0;
    }
    virtual int StageEntity_v00(StageVolume* out);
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
    void SetShape(void* s)
    {
        ownShape = 1;
        shape = s;
        single.SetShape(s);
        ApplyIgnored();
    }
    void SetIgnored(IgnoreList* list, int own)
    {
        if (ownsIgnored) {
            mark.Release();
            if (ignored) ResultPool::Delete(ignored);
        }
        ignored = list;
        if (!list) {
            ownsIgnored = 0;
            if (ownShape) {
                selectShape = 0;
                ignoreActor = 0;
            }
        } else {
            ownsIgnored = own;
            if (ownsIgnored && ignored->pool) mark.Set(ignored->pool);
            if (ownShape) {
                int n = ignored->count;
                if (n > 1) {
                    selectShape = 1;
                } else {
                    selectShape = 0;
                    if (n == 1) ignoreActor = ignored->data[0];
                    else ignoreActor = 0;
                }
            }
        }
    }
};

// CQueryLine.
class LineQuery : public HitQuery {
public:
    RayShape ray;                   // 0x5C

    LineQuery() : HitQuery(kClass_64000000[0])
    {
        selectShape = 0;
        SetShape(&ray);
    }
    ~LineQuery();                                                       // CastQuery__dtor_a
    virtual int StageEntity_v00(StageVolume* out);
    RayShape& GetRay() { return ray; }
};
SIZE_CHECK(LineQuery, 0x90);

// OwnedObbShape.
struct QueryBox : ObbShape {
    Mtx33 ownRot;       // 0x28
    Vec3f ownPos;       // 0x4C

    QueryBox()
    {
        type = kShapeObb;
        rot = &ownRot;
        pos = &ownPos;
    }
};
SIZE_CHECK(QueryBox, 0x58);

// CQueryObb.
class BoxQuery : public HitQuery {
public:
    QueryBox box;       // 0x5C

    BoxQuery() : HitQuery(kClass_QueryObb[0]) { SetShape(&box); }
    ~BoxQuery();                                                        // 0x801816FC
    virtual int StageEntity_v00(StageVolume* out);
    virtual const char* GetTypeName();
    QueryBox& Box() { return box; }
};

SIZE_CHECK(BoxQuery, 0xB4);

// CCollisionMgr::Find.
static inline PooledListChunk* Find(HitQuery* query)
{
    CCollisionMgr* world = gCollision;
    MarkPool* pool = &world->pool;
    PooledListChunk* result = CCollisionMgr::NewResult(pool);
    if (!result) return 0;
    world->Cast(result, pool, (CStageEntity*)query);
    if (!result->items) {
        ResultPool::Delete(result);
        result = 0;
    }
    return result;
}
static inline int Cast(LineQuery& query, RayHit& hit)
{
    return hit.Fill(query.GetRay(), Find(&query));
}

// Copies the box and the frame that `from` points to.
static inline void SetBox(QueryBox& box, const ObbShape& from)
{
    box.box.lo = from.box.lo;
    box.box.hi = from.box.hi;
    box.radius = from.radius;
    box.ownRot.Assign(*from.rot);
    box.ownPos = *from.pos;
}

static inline Vec3f Value(const Vec3f& v) { return Vec3f(v.x, v.y, v.z); }
// Layers that the weapon does not hit.
static inline Flags& ExcludedLayers(WeaponDef* def) { return *(Flags*)&def->unk_44; }

// Finds what the weapon hits: first anything inside its box, else the nearest hit of up to three lines. The first line
// has the length of the blade and lies halfway between the previous and the present one; the others go from the previous
// and from the present tip to its end. Returns 1 and fills `hit` if there is something. The normal becomes the direction
// from the present tip to the previous one. An enemy that has phased out is only hit by weapon type 0x54.
int MeleeWeapon::TestHit(CActor* owner, RayHit* hit, RingRef<CActor>* ignore)
{
    IgnoredActors ignored;
    if (active) {
        gCollision->pool.Rewind();
        BoxQuery query;
        SetBox(query.Box(), box);
        query.includeMask = kLayer1FBFFFFF;
        query.excludeMask = ExcludedLayers(def);
        ignored.Create(&gCollision->pool);
        ignored.Add(owner);
        for (int i = 0; i < ignore->Count(); i++) ignored.Add(ignore->At(i));
        query.SetIgnored(ignored.list, 0);
        PooledListChunk* contacts = Find(&query);
        int found = 0;
        if (contacts) {
            hit->contact = contacts->items;
            if (hit->contact) found = 1;
        }
        if (found) {
            hit->entity = hit->contact->b;
            hit->actor = (CActor*)hit->entity;
            CollisionPair* pair = hit->contact->touches->pair;
            if (pair->kind == kPairObbObb) {
                ObbObbPair__GetContact(pair, &hit->pos, &hit->normal);
            } else {
                hit->pos = box.Pos();
                hit->normal.Set(0.0f, 1.0f, 0.0f);
            }
        }
        if (!found) {
            Segment line;
            line.a = (lastStart + start) * 0.5f;
            line.b = (lastEnd + end) * 0.5f;
            Vec3f blade = line.b - line.a;
            Vec3f size = Value(Def(this)->record->end) - Value(Def(this)->record->start);
            float length = size.Length();
            Normalize(blade);
            blade *= length;
            line.b = line.a + blade;
            LineQuery lineQuery;
            lineQuery.excludeMask = ExcludedLayers(def);
            lineQuery.SetIgnored(ignored.list, 0);
            lineQuery.GetRay().SetMode(kRayNearest);
            lineQuery.GetRay().Set(line.a, line.b - line.a);
            found = Cast(lineQuery, *hit);
            if (!found) {
                line.a = lastEnd;
                lineQuery.GetRay().Set(line.a, line.b - line.a);
                found = Cast(lineQuery, *hit);
                if (!found) {
                    line.a = end;
                    lineQuery.GetRay().Set(line.a, line.b - line.a);
                    found = Cast(lineQuery, *hit);
                }
            }
        }
        if (found) {
            if (def->type != 0x54 && IsType(hit->actor, kClass_Enemy)) {
                int phasing = ((CEnemy*)(CActor*)hit->actor)->phasingState;
                if (phasing == 4 || phasing == 2) found = 0;
            }
        }
        if (found) {
            Vec3f swing = lastEnd - end;
            if (Normalize(swing) == 1) hit->normal = swing;
        }
        return found;
    }
    return 0;
}

// The same as the FitBox above without the copies of the corners.
static inline void FitBox(ObbShape& box, const Vec3f& lo, const Vec3f& hi)
{
    {
        Vec3f a = Abs(lo);
        Vec3f b = Abs(hi);
        box.box.hi = Max(a, b);
        box.box.lo = -box.box.hi;
    }
    box.radius = box.box.hi.Length();
}

// v * m, through getters: the inline levels decide where the compiler forgets the values that it has loaded.
static inline float Element(const Mat33& m, int i) { return m.m[i]; }
static inline Vec3f Transform(const Vec3f& v, const Mat33& m)
{
    return Vec3f(X(v) * Element(m, 0) + Y(v) * Element(m, 3) + Z(v) * Element(m, 6),
                 X(v) * Element(m, 1) + Y(v) * Element(m, 4) + Z(v) * Element(m, 7),
                 X(v) * Element(m, 2) + Y(v) * Element(m, 5) + Z(v) * Element(m, 8));
}

// A macro: a function gives other code.
#define BLADES ((BladeSpans*)&lastStart)

// Moves the blade and its box with the hand of the owner. Without a hand, or while it does not strike, the weapon is
// inactive. In the first active frame the previous blade is the present one.
void MeleeWeapon::Update(CActor* owner, int part, int strike, Vec3f*, short ticks, S32* fire, Vec3f*, float, int)
{
    MeleeWeaponDef*& def = (MeleeWeaponDef*&)this->def;
    Mtx33 turned;
    Mat33 hand;
    Vec3f pos;
    if (!Weapon__UpdatePose(this, (char*)owner, part, &hand, &turned, &pos, ticks, fire)) {
        active = 0;
        return;
    }
    if (!strike) {
        active = 0;
        return;
    }
    BLADES->last.Set(BLADES->now.a, BLADES->now.b);
    Vec3f newStart = pos + Transform(def->start * scale, hand);
    Vec3f newEnd = pos + Transform(def->end * scale, hand);
    Mat33 handRotation;
    F32 scaleX, scaleY, scaleZ;
    F32 shear0, shear1, shear2;
    Matrix3__Decompose(&hand, &handRotation, &scaleX, &scaleY, &scaleZ, &shear0, &shear1, &shear2);
    Vec3f handScale(scaleX, scaleY, scaleZ);
    center = Transform(Transform(handScale, Mat33(def->offset)), hand) + pos;
    Mat33 turn;
    turn.SetIdentity();
    if (LenSq(def->angles) > 0.0f) turn.SetEuler(def->angles);
    rotation.Assign(turn);
    rotation.Mul(handRotation);
    Segment corners;
    Vec3f size;
    size = Transform(def->size, Mat33(handScale));
    corners.Set(-Transform(size * 0.5f, Mat33(handScale)), Transform(size * 0.5f, Mat33(handScale)));
    FitBox(box, corners.a, corners.b.Ref());
    BLADES->now.Set(newStart, newEnd);
    int on = 1;
    if (!active) {
        BLADES->last.Set(BLADES->now.a, BLADES->now.b);
        active = on;
    }
}

// Sound and effect of a hit.
extern "C" void MeleeWeapon__PlayHitEffects(MeleeWeapon* self, Vec3f* pos)
{
    MeleeRecord* record = Def(self)->record;
    const char* sound = record->hitSound;
    const char* effect = record->hitEffect;
    if (sound) Sfx__Play3DAtPos(sound, pos, 0);
    if (effect) ParticleEffect__Spawn(effect, pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
}
