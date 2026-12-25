// CMover: makes room where a flight ends, the save record, the type name, and the range limit of a flight.
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/floater.h"
#include "game/query.h"
#include "game/save.h"

extern "C" {
extern char ObbObbPair__vtable[], PooledObject__vtable[];     // vtables of ObbObbPair and PooledObject
extern char CStageEntity__vtable[], CQuery__vtable[], CQueryXZ__vtable[];   // the last one is of CQueryXZ
extern char SingleShapeInterface__vtable[], PooledListChunk__vtable[];     // vtables of SingleShapeInterface and PooledListChunk
}

enum { kMoverRecordMagic = 0x12345678 };

// Saved state of a mover, in front of the record of CFloater.
struct MoverRecord {
    S32 magic;                      // kMoverRecordMagic, not checked
    F32 groundY;
    F32 stepUpHeight;               // 0x08
    F32 friction;
    F32 gravity;                    // 0x10
    S32 groundSurface;
    S32 pad;                        // 0x18
    S32 unk_1C;
    F32 density;                    // 0x20
    BallisticPath ballistic;        // 0x24
    S32 unk_60;
    U32 mount;                      // 0x64, CActor::saveKey, 0 for none
    U32 ignoreSupport;              // 0x68, the same
    U32 frictionEnabled : 1;        // 0x6C
    U32 ignoreGroundCol : 1;
    U32 hasNavigator : 1;           // a MoverNavigator follows
    U32 keepAwayFromWall : 1;
    U32 allowDisplace : 1;
    U32 onGround : 1;
    U32 noCliffFalls : 1;
    U32 planeFitAlwaysVertical : 1;
    U32 positionLocked : 1;
    U32 playerDisplace : 1;
    S32 pushedHint;                 // 0x70
};
SIZE_CHECK(MoverRecord, 0x74);

static inline void SetXYZ(Vec3f& v, float x, float y, float z) { v.SetX(x); v.SetY(y); v.SetZ(z); }
static inline float SquaredLength(const Vec3f& v) { const Vec3f& s = (v * v).Ref(); return s.X() + s.Y() + s.Z(); }
static inline int NormalizeXYZ(Vec3f& v)
{
    float l = sqrtf(SquaredLength(v));
    if (IsZero(l, 1.0f)) return 0;
    v *= 1.0f / l;
    return 1;
}

// ObbObbPair with an inline destructor, for a test on the stack.
struct LocalPooled {
    GP(MarkPool) pool;
    S32 links[3];
    GP(char) vtable;
    LocalPooled(MarkPool* p) { vtable = PooledObject__vtable; pool = p; }
    ~LocalPooled() { vtable = PooledObject__vtable; }
};
struct LocalPair : LocalPooled {
    S32 kind;                       // CollisionPairKind
    GP(ObbShape) a;
    GP(ObbShape) b;
    LocalPair(MarkPool* p, int k, ObbShape* x, ObbShape* y) : LocalPooled(p) { vtable = ObbObbPair__vtable; kind = k; a = x; b = y; }
};
struct LocalObbPair : LocalPair {
    U32 done;
    char results[0x154];
    Vec3f points[48];               // 0x178
    char result[0x28];
    LocalObbPair(ObbShape* x, ObbShape* y) : LocalPair(0, kPairObbObb, x, y) { done = 0; }
};
SIZE_CHECK(LocalObbPair, sizeof(ObbObbPair));

// CQueryXZ with the vtable pointers as members: the constructors of the shared class store in another order.
struct Layers {
    U32 v;
    Layers& operator=(const Layers& o) { v = o.v; return *this; }
    void operator|=(const Layers& o) { v |= o.v; }
};
#define LAYERS(flags) (*(const Layers*)&(flags))
struct ClassId { S32 w[4]; };

struct LocalEntity {
    ClassId type;
    Layers category, includeMask, includeLacking, excludeMask, excludeLacking;
    S32 selectShape;
    GP(CActor) ignoreActor;
    GP(void) shape;
    GP(char) vtable;
    LocalEntity(const ClassId& id)
    {
        vtable = CStageEntity__vtable;
        type = id;
        category = LAYERS(kLayerNone);
        includeMask = LAYERS(kLayerAll);
        includeLacking = LAYERS(kLayerNone);
        excludeMask = LAYERS(kLayerNone);
        excludeLacking = LAYERS(kLayerNone);
        selectShape = 1;
        ignoreActor = 0;
        shape = 0;
    }
};
struct LocalRay {
    S32 type;
    Vec3f start, dir;
    U32 flags;
    F32 t0, t1, t;
    GP(CollisionPair) hit;
    S32 active;
    Vec3f end;                      // CQueryXZ::end

    static U32 Mix(U32 f, U32 bits, U32 mask) { return (f & ~mask) | (bits & mask); }
    LocalRay()
    {
        type = kShapeRay;
        SetXYZ(start, 0.0f, 0.0f, 0.0f);
        SetXYZ(dir, 1.0f, 0.0f, 0.0f);
        t1 = 1.0f;
        U32 f = 0;
        f = Mix(f, kRayHitBoth, kRaySideMask);
        f = Mix(f, kRaySegment, kRayRangeMask);
        f = Mix(f, kRayAll, kRayModeMask);
        flags = f;
        active = 0;
        t0 = 0.0f;
    }
    void Init(U32 mode, float a, float b)
    {
        t0 = a;
        t1 = b;
        flags = (flags & ~kRaySideMask) | (kRayHitBoth & kRaySideMask);
        flags = (flags & ~kRayRangeMask) | (kRaySegment & kRayRangeMask);
        flags = (flags & ~kRayModeMask) | (mode & kRayModeMask);
    }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
};
struct LocalShape {
    GP(char) vtable;
    GP(LocalRay) shape;
    LocalShape() { vtable = SingleShapeInterface__vtable; shape = 0; }
    void SetShape(LocalRay* s) { shape = s; }
};
struct LocalQueryBase : LocalEntity {
    LocalQueryBase(const ClassId& id) : LocalEntity(id) { vtable = CQuery__vtable; }
};
struct LocalQuery : LocalQueryBase {
    S32 ownShape;
    LocalShape single;
    GP(IgnoreList) ignored;
    S32 ownsIgnored;
    PoolMark mark;

    LocalQuery(const ClassId& id) : LocalQueryBase(id)
    {
        category |= LAYERS(kLayerQueries);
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
    void FreeIgnored()
    {
        if (ownsIgnored) {
            mark.Release();
            if (ignored) {
                IgnoreList* l = ignored;
                PoolDelete(l);
            }
        }
    }
    void Ignore(CActor* actor)
    {
        FreeIgnored();
        if (ownShape) {
            selectShape = 0;
            ignoreActor = actor;
        }
        if (!actor) {
            ignored = 0;
            ownsIgnored = 0;
        } else {
            ignored = CQuery::MakeIgnoreList(gCollisionPool, actor, 0);
            MarkPool* p = gCollisionPool;
            ownsIgnored = 1;
            mark.Set(p);
        }
    }
};
struct LocalQueryXZBase : LocalQuery {
    LocalQueryXZBase(const ClassId& id) : LocalQuery(id) { vtable = CQueryXZ__vtable; }
};
struct LocalQueryXZ : LocalQueryXZBase {
    LocalRay ray;

    void SetTop(float y) { ray.Start().y = y; SetXYZ(ray.Dir(), 0.0f, -1.0f, 0.0f); }
    void SetXZ(float x, float z) { ray.Start().x = x; ray.Start().z = z; }
    void Set(float x, float y, float z) { SetTop(y); SetXZ(x, z); }
    void Above(const Vec3f& p, float h) { Set(p.x, p.y + h, p.z); }
    LocalQueryXZ(const ClassId& id = *(const ClassId*)kClass_QueryXZ) : LocalQueryXZBase(id)
    {
        selectShape = 0;
        ownShape = 1;
        shape = &ray;
        single.SetShape(&ray);
        ApplyIgnored();
        ray.Init(kRayNearest, 0.0f, kQueryXZLength);
        SetTop(kQueryXZHeight);
        SetXZ(0.0f, 0.0f);
    }
};
SIZE_CHECK(LocalQueryXZ, sizeof(CQueryXZ));

static inline void SetUnitX(Vec3f& v) { v.x = 1.0f; v.y = 0.0f; v.z = 0.0f; }

// Pushes the mover sideways out of every floater whose box overlaps its own, by the size of both boxes, and puts it
// back on the ground. Large ones (half diagonal above 31.6) are left out.
extern "C" void CMover__PushOutOfOthers(CMover* self)
{
    float size = SquaredLength(self->box.box.hi);
    ActorListNode* node = gActorMgr->protagonists.Next(0);
    while (node) {
        CProtagonist* other = (CProtagonist*)(CActor*)node->actor;
        node = gActorMgr->protagonists.Next(node);
        if (other == self) continue;
        if (!IsType(other, kClass_Floater)) continue;
        float otherSize = SquaredLength(other->Shape()->box.hi);
        if (otherSize > 1000.0f) continue;
        Vec3f away = self->Pos() - other->Pos();
        if (SquaredLength(away) >= size + otherSize) continue;
        LocalObbPair pair(self->Shape(), other->Shape());
        if (ObbObbPair__Test((ObbObbPair*)&pair)) {
            SetY(away, 0.0f);
            if (!NormalizeXYZ(away)) SetUnitX(away);
            away *= sqrtf(size + otherSize);
            self->CActor::pos += away;
            gCollision->pool.Rewind();
            LocalQueryXZ ground;
            ground.excludeMask = LAYERS(kLayer02000000);
            ground.Ignore(self);
            ground.Above(self->Pos(), 1.0f);
            if (gCollision->Find((CStageEntity*)(void*)&ground)) SetY(self->CActor::pos, ground.ray.end.y);
            self->UpdateObbCenter();
            CQueryXZ__dtor(&ground, 2);
        }
    }
}

// Size of the mover's part of the record, a multiple of 16.
extern "C" int CMover__OwnSaveSize(CMover* self)
{
    int size = sizeof(MoverRecord);
    if (self->navigator) size = sizeof(MoverRecord) + sizeof(MoverNavigator);
    return Align16(size);
}

int CMover::GetSaveSize() { return CMover__OwnSaveSize(this) + CFloater::GetSaveSize(); }

int CMover::SaveRestore(void* data, int save)
{
    MoverRecord* record = (MoverRecord*)data;
    int size = sizeof(MoverRecord);
    if (save) {
        record->magic = kMoverRecordMagic;
        record->groundY = groundY;
        record->stepUpHeight = stepUpHeight;
        record->friction = friction;
        record->gravity = gravity;
        record->groundSurface = groundSurface;
        record->pad = pad;
        record->density = density;
        record->ballistic = ballistic;
        record->frictionEnabled = frictionEnabled;
        record->ignoreGroundCol = ignoreGroundCol;
        record->unk_60 = 0;
        record->hasNavigator = 0;
        record->keepAwayFromWall = keepAwayFromWall;
        record->allowDisplace = allowDisplace;
        record->onGround = onGround;
        record->noCliffFalls = noCliffFalls;
        record->planeFitAlwaysVertical = planeFitAlwaysVertical;
        record->positionLocked = positionLocked;
        record->mount = mount ? mount->saveKey : 0;
        record->ignoreSupport = ignoreSupport ? ignoreSupport->saveKey : 0;
        record->playerDisplace = playerDisplace;
        record->pushedHint = pushedHint;
        if (navigator) {
            record->hasNavigator = 1;
            MoverNavigator__Serialize(navigator, (MoverNavigator*)((char*)record + size), 1);
            size = sizeof(MoverRecord) + sizeof(MoverNavigator);
        }
        size = Align16(size);
        CFloater::SaveRestore((char*)record + size, save);
    } else {
        groundY = record->groundY;
        stepUpHeight = record->stepUpHeight;
        friction = record->friction;
        gravity = record->gravity;
        groundSurface = record->groundSurface;
        pad = record->pad;
        density = record->density;
        ballistic = record->ballistic;
        frictionEnabled = record->frictionEnabled;
        ignoreGroundCol = record->ignoreGroundCol;
        keepAwayFromWall = record->keepAwayFromWall;
        allowDisplace = record->allowDisplace;
        onGround = record->onGround;
        noCliffFalls = record->noCliffFalls;
        planeFitAlwaysVertical = record->planeFitAlwaysVertical;
        positionLocked = record->positionLocked;
        mount = 0;
        if (record->mount) mount = (CMover*)CActorMgr__FindBySaveKey(record->mount);
        ignoreSupport = 0;
        if (record->ignoreSupport) ignoreSupport = (CActor*)CActorMgr__FindBySaveKey(record->ignoreSupport);
        playerDisplace = record->playerDisplace;
        pushedHint = record->pushedHint;
        int hasNavigator = record->hasNavigator;
        if (hasNavigator) {
            MoverNavigator* saved = (MoverNavigator*)((char*)record + sizeof(MoverRecord));
            if (!navigator) CMover__EnsureNavigator(this);
            MoverNavigator__Serialize(navigator, saved, 0);
            size = sizeof(MoverRecord) + sizeof(MoverNavigator);
        } else {
            if (navigator) delete navigator;
            navigator = 0;
        }
        size = Align16(size);
        CFloater::SaveRestore((char*)record + size, save);
    }
    return CMover::GetSaveSize();
}

// CMover::GetTypeName. As a member it would emit the vtables of the class here.
extern "C" const char* CMover__GetTypeName() { return "Mover"; }

// Removes a mover that has flown more than 30 units (in the plane) from where the flight started.
extern "C" void CMover__CheckBallisticRange(CMover* self)
{
    Vec3f start, now, flown;
    start.Zero();
    now.Zero();
    flown.Zero();
    start = self->ballistic.from;
    now = self->CActor::pos;
    flown = now - start;
    if (LenXZ(flown) > 30.0f) CActor__MarkForDeath(self, 0.0f);
}
