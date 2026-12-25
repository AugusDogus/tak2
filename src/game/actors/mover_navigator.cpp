// MoverNavigator: walks a mover to an actor or a point, around obstacles and not over cliffs (Mover__InitNavigate, Mover__Navigate).
#define OWNS_801F8C58
#include "game/functions.h"
#include "game/floater.h"
#include "game/offset.h"
#include "game/offset.h"
#include "game/offset.h"
#include "game/query.h"

extern "C" {
extern Vec3f lbl_803D5604;              // where the navigator that runs now wants to go
extern Vec3f lbl_803D613C;              // zero
extern F32 lbl_80406F70;                // pi / 2

extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B70[], lbl_80384B20[];   // the last two: CQueryLine, CQueryXZ
extern char lbl_80344E68[], lbl_80344E50[];     // vtables of SingleShapeInterface and PooledListChunk

extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B70[], lbl_80384B20[];   // the last two: CQueryLine, CQueryXZ
extern char lbl_80344E68[], lbl_80344E50[];     // vtables of SingleShapeInterface and PooledListChunk

IgnoreList* MakeIgnoreList(CActor*, ...) asm("CCollisionMgr__MakeIgnoreList");    // the actors up to the first 0

void MoverNavigator__InitToPoint(MoverNavigator* nav, float x, float z, float speed, int moveAnim, float turnSpeed, int turnRightAnim, int turnLeftAnim,
    int moveWhileTurning, float radius, int stopAtRadius, int snapToRadius, int avoidObstacles, int leadTarget);
void MoverNavigator__UpdateTarget(MoverNavigator* nav);
int MoverNavigator__ProbeDirection(MoverNavigator* nav, float yaw, float dist, int bit);
void MoverNavigator__SetDetour(MoverNavigator* nav, float yaw, float dist, int bit);
int MoverNavigator__IsCliffAhead(MoverNavigator* nav);
int MoverNavigator__IsCliffInDirection(MoverNavigator* nav, const Vec3f* dir);
float MoverNavigator__ProbeDistance(CSimple* actor, float dist, float radius);
void Mover__CompactStateList(MoverNavigator* nav);
}

// Members of MoverNavigator that the header does not name yet.
#define NAV_POINT(nav) OFF(GP(Vec3f), nav, 0xC)             // target without an actor, followed when it moves
#define NAV_BLOCKED(nav) OFF(S32, nav, 0x68)                // directions that something blocks, bits of ProbeBit
#define NAV_PROBED(nav) OFF(S32, nav, 0x6C)                 // directions that were tested
#define NAV_MOVE_WHILE_TURNING(nav) OFF(S32, nav, 0x7C)     // walks at once instead of turning on the spot
#define NAV_STOP_AT_RADIUS(nav) OFF(S32, nav, 0x80)
#define NAV_SNAP_TO_RADIUS(nav) OFF(S32, nav, 0x84)         // put back onto the circle when it is nearer
#define NAV_AVOID_OBSTACLES(nav) OFF(S32, nav, 0x8C)
#define NAV_DETOUR(nav) OFF(S32, nav, 0x90)                 // targetPos is beside an obstacle
#define NAV_DETOUR_POSITIVE(nav) OFF(S32, nav, 0x94)        // the last detour was at a positive angle
#define NAV_TARGET_MOVED(nav) OFF(S32, nav, 0x98)           // targetPos or the speed changed, turn again
#define NAV_LEAD_TARGET(nav) OFF(S32, nav, 0x9C)            // aims ahead of a target that moves

// targetPos is the point that the owner walks to now, waypoint the fixed target that it was given.

// The owner is always a mover.
#define OWNER(nav) ((CMover*)(CSimple*)(nav)->owner)

// Members of MoverNavigator that the header does not name yet.
#define NAV_POINT(nav) OFF(GP(Vec3f), nav, 0xC)             // target without an actor, followed when it moves
#define NAV_BLOCKED(nav) OFF(S32, nav, 0x68)                // directions that something blocks, bits of ProbeBit
#define NAV_PROBED(nav) OFF(S32, nav, 0x6C)                 // directions that were tested
#define NAV_MOVE_WHILE_TURNING(nav) OFF(S32, nav, 0x7C)     // walks at once instead of turning on the spot
#define NAV_STOP_AT_RADIUS(nav) OFF(S32, nav, 0x80)
#define NAV_SNAP_TO_RADIUS(nav) OFF(S32, nav, 0x84)         // put back onto the circle when it is nearer
#define NAV_AVOID_OBSTACLES(nav) OFF(S32, nav, 0x8C)
#define NAV_DETOUR(nav) OFF(S32, nav, 0x90)                 // targetPos is beside an obstacle
#define NAV_DETOUR_POSITIVE(nav) OFF(S32, nav, 0x94)        // the last detour was at a positive angle
#define NAV_TARGET_MOVED(nav) OFF(S32, nav, 0x98)           // targetPos or the speed changed, turn again
#define NAV_LEAD_TARGET(nav) OFF(S32, nav, 0x9C)            // aims ahead of a target that moves

// targetPos is the point that the owner walks to now, waypoint the fixed target that it was given.

// The owner is always a mover.
#define OWNER(nav) ((CMover*)(CSimple*)(nav)->owner)

// Members of MoverNavigator that the header does not name yet.
#define NAV_POINT(nav) OFF(GP(Vec3f), nav, 0xC)             // target without an actor, followed when it moves
#define NAV_BLOCKED(nav) OFF(S32, nav, 0x68)                // directions that something blocks, bits of ProbeBit
#define NAV_PROBED(nav) OFF(S32, nav, 0x6C)                 // directions that were tested
#define NAV_MOVE_WHILE_TURNING(nav) OFF(S32, nav, 0x7C)     // walks at once instead of turning on the spot
#define NAV_STOP_AT_RADIUS(nav) OFF(S32, nav, 0x80)
#define NAV_SNAP_TO_RADIUS(nav) OFF(S32, nav, 0x84)         // put back onto the circle when it is nearer
#define NAV_AVOID_OBSTACLES(nav) OFF(S32, nav, 0x8C)
#define NAV_DETOUR(nav) OFF(S32, nav, 0x90)                 // targetPos is beside an obstacle
#define NAV_DETOUR_POSITIVE(nav) OFF(S32, nav, 0x94)        // the last detour was at a positive angle
#define NAV_TARGET_MOVED(nav) OFF(S32, nav, 0x98)           // targetPos or the speed changed, turn again
#define NAV_LEAD_TARGET(nav) OFF(S32, nav, 0x9C)            // aims ahead of a target that moves

// targetPos is the point that the owner walks to now, waypoint the fixed target that it was given.

// The owner is always a mover.
#define OWNER(nav) ((CMover*)(CSimple*)(nav)->owner)

// MoverNavigator::state
enum NavigateState {
    NAVIGATE_TURN = 0,          // starts to turn towards targetPos
    NAVIGATE_TURNING = 1,       // turns on the spot
    NAVIGATE_START = 2,
    NAVIGATE_CURVE = 3,         // turns while it walks
    NAVIGATE_STRAIGHT = 4,
    NAVIGATE_ARRIVED = 5
};

// Result of Mover__Navigate.
enum NavigateResult {
    NAVIGATE_UNDER_WAY = 0,
    NAVIGATE_AT_TARGET = 1,
    NAVIGATE_IN_RADIUS = 2,
    NAVIGATE_CLIFF = 3
};

// The middle ray of each direction that MoverNavigator__ProbeDirection tests. The next two bits are the rays at its sides, +x and -x.
enum ProbeBit {
    PROBE_AHEAD = 1,
    PROBE_PLUS_45 = 8,
    PROBE_PLUS_90 = 0x40,
    PROBE_MINUS_45 = 0x200,
    PROBE_MINUS_90 = 0x1000
};

// CQueryLine and CQueryXZ with the vtable pointers as members: the constructors of the shared classes store in another order.
struct LocalEntity {
    TypeId type;
    Flags category, includeMask, includeLacking, excludeMask, excludeLacking;
    S32 selectShape;
    GP(CActor) ignoreActor;
    GP(void) shape;
    GP(char) vtable;
    LocalEntity(const TypeId& id)
    {
        vtable = CStageEntity__vtable;
        type = id;
        category = kLayerNone;
        includeMask = kLayerAll;
        includeLacking = kLayerNone;
        excludeMask = kLayerNone;
        excludeLacking = kLayerNone;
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

    static U32 Mix(U32 f, U32 bits, U32 mask) { return (f & ~mask) | (bits & mask); }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
    void Set(const Vec3f& s, const Vec3f& d) { start = s; dir = d; }
    void SetMode(U32 k) { flags = (flags & ~kRayModeMask) | (k & kRayModeMask); }
    void Init(U32 mode, float a, float b)
    {
        t0 = a;
        t1 = b;
        flags = (flags & ~kRaySideMask) | (kRayHitBoth & kRaySideMask);
        flags = (flags & ~kRayRangeMask) | (kRaySegment & kRayRangeMask);
        flags = (flags & ~kRayModeMask) | (mode & kRayModeMask);
    }
};
struct SegmentRay : LocalRay {
    SegmentRay()
    {
        type = kShapeRay;
        ZeroVec(start);
        dir.Set(1.0f, 0.0f, 0.0f);
        t0 = 0.0f;
        t1 = 1.0f;
        flags = 0;
        flags = (flags & ~kRaySideMask) | (kRayHitBoth & kRaySideMask);
        flags = (flags & ~kRayRangeMask) | (kRaySegment & kRayRangeMask);
        flags = (flags & ~kRayModeMask) | (kRayAll & kRayModeMask);
        active = 0;
    }
};
struct DownRay : LocalRay {
    Vec3f end;                      // CQueryXZ::end
    DownRay()
    {
        type = kShapeRay;
        ZeroVec(start);
        dir.Set(1.0f, 0.0f, 0.0f);
        active = 0;
        U32 f = 0;
        f = Mix(f, kRayHitBoth, kRaySideMask);
        f = Mix(f, kRaySegment, kRayRangeMask);
        t0 = 0.0f;
        t1 = 1.0f;
        flags = Mix(f, kRayAll, kRayModeMask);
    }
};
struct LocalShape {
    GP(char) vtable;
    GP(LocalRay) shape;
    LocalShape() { vtable = lbl_80344E68; shape = 0; }
    void SetShape(LocalRay* s) { shape = s; }
};
struct LocalQueryBase : LocalEntity {
    LocalQueryBase(const TypeId& id) : LocalEntity(id) { vtable = CQuery__vtable; }
};
struct LocalQuery : LocalQueryBase {
    S32 ownShape;
    LocalShape single;
    GP(IgnoreList) ignored;
    S32 ownsIgnored;
    PoolMark mark;

    LocalQuery(const TypeId& id) : LocalQueryBase(id)
    {
        category |= kLayer20000000;
        ignored = 0;
        ownsIgnored = 0;
        selectShape = 1;
        ignoreActor = 0;
        ownShape = 0;
    }
    void ApplyList()
    {
        int n = ignored->count;
        if (n > 1) {
            selectShape = 1;
        } else {
            selectShape = 0;
            if (n == 1) ignoreActor = ignored->data[0];
            else ignoreActor = 0;
        }
    }
    void ApplyIgnored()
    {
        if (ignored == 0) {
            selectShape = 0;
            ignoreActor = 0;
            return;
        }
        ApplyList();
    }
    void SetShape(LocalRay* s)
    {
        selectShape = 0;
        ownShape = 1;
        shape = s;
        single.SetShape(s);
        ApplyIgnored();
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
            ignoreActor = actor;
            selectShape = 0;
        }
        if (!actor) {
            ignored = 0;
            ownsIgnored = 0;
        } else {
            ignored = CQuery::MakeIgnoreList(gCollisionInner, actor, 0);
            MarkPool* p = gCollisionInner;
            ownsIgnored = 1;
            mark.Set(p);
        }
    }
    void SetIgnored(IgnoreList* list, int own)
    {
        FreeIgnored();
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
            if (ownShape) ApplyList();
        }
    }
};
struct LineQueryBase : LocalQuery {
    LineQueryBase(const TypeId& id) : LocalQuery(id) { vtable = lbl_80384B70; }
};
struct LineQuery : LineQueryBase {
    SegmentRay ray;
    SegmentRay& GetRay() { return ray; }
    LineQuery* Self() { return this; }
    LineQuery(const TypeId& id = kClass_64000000[0]) : LineQueryBase(id) { SetShape(&ray); }
    void Destroy(int flags) asm("CastQuery__dtor_a");
};
SIZE_CHECK(LineQuery, sizeof(CQueryLine));
struct GroundQueryBase : LocalQuery {
    GroundQueryBase(const TypeId& id) : LocalQuery(id) { vtable = lbl_80384B20; }
};
struct GroundQuery : GroundQueryBase {
    DownRay ray;

    void SetTop(float y) { ray.Start().y = y; ray.Dir().Set(0.0f, -1.0f, 0.0f); }
    void SetXZ(float x, float z) { ray.Start().x = x; ray.Start().z = z; }
    void Set(float x, float y, float z) { SetTop(y); SetXZ(x, z); }
    void Above(const Vec3f& p, float h) { Set(p.x, p.y + h, p.z); }
    GroundQuery(const TypeId& id = kClass_68000000[0]) : GroundQueryBase(id)
    {
        SetShape(&ray);
        ray.Init(kRayNearest, 0.0f, lbl_80405908);
        SetTop(lbl_80405900);
        SetXZ(0.0f, 0.0f);
    }
    void Destroy(int flags) asm("CQuery__dtor");
};
SIZE_CHECK(GroundQuery, sizeof(CQueryXZ));

// PooledListChunk whose constructor stores the pool first, and CCollisionMgr::Find with it.
struct LocalResult {
    GP(MarkPool) pool;
    S32 links[3];
    GP(char) vtable;
    GP(void) items;
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, MarkPool* p) throw() { return p->Alloc(n); }
    LocalResult(MarkPool* p) { pool = p; vtable = lbl_80344E50; items = 0; }
};
static inline LocalResult* NewResult(MarkPool* p)
{
    if (p) return new (p) LocalResult(p);
    return new LocalResult(p);
}
static inline LocalResult* Find(CCollisionMgr* world, LineQuery* query)
{
    MarkPool* p = &world->pool;
    LocalResult* n = NewResult(p);
    if (!n) return 0;
    CCollisionMgr__Cast(world, n, p, query);
    if (!n->items) {
        PoolDelete((PooledObject*)(void*)n);
        n = 0;
    }
    return n;
}

static inline Vec3f BoxCenter(CMover* mover) { return mover->obbCenterLocal; }

static inline int IsTurning(CMover* mover)
{
    int r = 0;
    if (mover->rotatingToX || mover->rotatingToY || mover->rotatingToZ) r = 1;
    return r;
}

// Constructor.
extern "C" MoverNavigator* MoverNavigator__ctor(MoverNavigator* nav, CMover* owner)
{
    nav->owner = owner;
    nav->target = 0;
    NAV_POINT(nav) = 0;
    memset(nav->auxIgnore, 0, sizeof(nav->auxIgnore));
    Mover__CompactStateList(nav);
    nav->probe.Set(0.0f, 0.0f, LenXZ(nav->owner->box.box.hi) + BoxCenter(owner).z + 0.5f);
    return nav;
}

// Starts to walk to an actor.
extern "C" void MoverNavigator__InitToActor(MoverNavigator* nav, CActor* target, float speed, float turnSpeed, int moveAnim, int turnRightAnim,
    int turnLeftAnim, int moveWhileTurning, float radius, int stopAtRadius, int snapToRadius, int avoidObstacles, int leadTarget)
{
    MoverNavigator__InitToPoint(nav, target->pos.x, target->pos.z, speed, moveAnim, turnSpeed, turnRightAnim, turnLeftAnim, moveWhileTurning, radius,
        stopAtRadius, snapToRadius, avoidObstacles, leadTarget);
    nav->target = target;
    Mover__CompactStateList(nav);
}

// Starts to walk to a point. An owner that is within 0.05 of it on both axes is put there and has arrived.
extern "C" void MoverNavigator__InitToPoint(MoverNavigator* nav, float x, float z, float speed, int moveAnim, float turnSpeed, int turnRightAnim,
    int turnLeftAnim, int moveWhileTurning, float radius, int stopAtRadius, int snapToRadius, int avoidObstacles, int leadTarget)
{
    nav->target = 0;
    NAV_POINT(nav) = 0;
    ZeroVec(nav->targetAdjust);
    nav->waypoint.Set(x, 0.0f, z);
    Mover__CompactStateList(nav);
    NAV_STOP_AT_RADIUS(nav) = stopAtRadius;
    NAV_SNAP_TO_RADIUS(nav) = snapToRadius;
    nav->radius = radius;
    NAV_AVOID_OBSTACLES(nav) = 0;
    nav->radiusSq = radius * radius;
    MoverNavigator__UpdateTarget(nav);
    OWNER(nav)->moveSpeed = speed;
    nav->speed = OWNER(nav)->moveSpeed;
    nav->turnSpeed = turnSpeed;
    nav->moveAnim = moveAnim;
    nav->turnRightAnim = turnRightAnim;
    nav->turnLeftAnim = turnLeftAnim;
    NAV_MOVE_WHILE_TURNING(nav) = moveWhileTurning;
    NAV_AVOID_OBSTACLES(nav) = avoidObstacles;
    NAV_LEAD_TARGET(nav) = leadTarget;
    nav->cliffCheck = 1;
    memset(nav->auxIgnore, 0, sizeof(nav->auxIgnore));
    nav->state = NAVIGATE_TURN;
    const Vec3f& goal = nav->targetPos;
    Vec3f& pos = nav->owner->CActor::pos;
    if (Abs(pos.x - goal.x) < 0.05f && Abs(pos.z - goal.z) < 0.05f) {
        pos.x = goal.x;
        nav->owner->CActor::pos.z = goal.z;
        nav->state = NAVIGATE_ARRIVED;
    }
}

// One step of the way. Returns a NavigateResult.
extern "C" int MoverNavigator__Update(MoverNavigator* nav)
{
    MoverNavigator__UpdateTarget(nav);
    if (nav->radiusSq != 0.0f) {
        Vec3f d = nav->owner->CActor::pos - lbl_803D5604;
        float distSq = LenSqXZ(d);
        if (distSq <= nav->radiusSq) {
            if (NAV_SNAP_TO_RADIUS(nav) && distSq < nav->radiusSq) {
                float yaw = Atan2(lbl_803D5604.x - nav->owner->CActor::pos.x, lbl_803D5604.z - nav->owner->CActor::pos.Ref().z);
                float s = sinf(yaw);
                float c = cosf(yaw);
                nav->owner->CActor::pos.x = lbl_803D5604.x - s * nav->radius;
                nav->owner->CActor::pos.z = lbl_803D5604.z - c * nav->radius;
            }
            if (NAV_STOP_AT_RADIUS(nav)) {
                CFloater__SetMovingToPos(nav->owner, 0);
                CSimple__ClearRotateToAngle(nav->owner);
            }
            return NAVIGATE_IN_RADIUS;
        }
    }
    if (LenSqXZ(nav->owner->vel) != 0.0f && MoverNavigator__IsCliffAhead(nav)) {
        CFloater__SetMovingToPos(nav->owner, 0);
        CSimple__ClearRotateToAngle(nav->owner);
        return NAVIGATE_CLIFF;
    }
    float yaw;
    switch (nav->state) {
    case NAVIGATE_TURN: {
        yaw = Atan2(nav->targetPos.x - nav->owner->CActor::pos.x, nav->targetPos.z - nav->owner->CActor::pos.z);
        if (Abs(WrapPi(yaw - nav->owner->angles.y)) < lbl_80406F88 * 5.0f) {
            CSimple__SetAngleY(nav->owner, yaw);
            CSimple__ClearRotateToAngle(nav->owner);
            nav->state = NAVIGATE_START;
        } else {
            nav->owner->vel = lbl_803D613C;
            CSimple__RotateToYAngleRotVel(nav->owner, yaw, nav->turnSpeed, 0.0f, 0.0f);
            int anim = nav->turnLeftAnim;
            if (nav->owner->angVel.y > 0.0f) anim = nav->turnRightAnim;
            if (anim != -1) CActor__StartAnimation(nav->owner, (U16)anim, 1, 0, 0);
            if (NAV_MOVE_WHILE_TURNING(nav)) {
                nav->state = NAVIGATE_START;
                CMover__MoveForward(nav->owner, OWNER(nav)->moveSpeed);
                nav->speed = OWNER(nav)->moveSpeed;
            } else {
                nav->state = NAVIGATE_TURNING;
            }
        }
        break;
    }
    case NAVIGATE_TURNING:
        if (!IsTurning(OWNER(nav))) nav->state = NAVIGATE_START;
        break;
    case NAVIGATE_START:
        if (IsTurning(OWNER(nav))) {
            CMover__MoveForward(nav->owner, OWNER(nav)->moveSpeed);
            nav->speed = OWNER(nav)->moveSpeed;
            nav->state = NAVIGATE_CURVE;
        } else {
            OWNER(nav)->Floater_v56(&nav->targetPos, 0.0f);
            nav->speed = OWNER(nav)->moveSpeed;
            nav->state = NAVIGATE_STRAIGHT;
        }
        if (nav->moveAnim != -1) CActor__StartAnimation(nav->owner, (U16)nav->moveAnim, 1, 0, 0);
        break;
    case NAVIGATE_CURVE: {
        Vec3f& goal = nav->targetPos;
        yaw = Atan2(goal.x - nav->owner->CActor::pos.x, goal.z - nav->owner->CActor::pos.z);
        if (Abs(WrapPi(yaw - nav->owner->angles.y)) < lbl_80406F88 * 5.0f) {
            CSimple__SetAngleY(nav->owner, yaw);
            CSimple__ClearRotateToAngle(nav->owner);
        } else if (NAV_TARGET_MOVED(nav)) {
            CSimple__RotateToYAngleRotVel(nav->owner, yaw, nav->turnSpeed, 0.0f, 0.0f);
        } else {
            // A point inside the turning circle cannot be reached: stop and turn on the spot.
            float turnRadius = OWNER(nav)->moveSpeed / nav->turnSpeed;
            Vec3f d = nav->owner->CActor::pos - nav->targetPos;
            if (LenSqXZ(d) < (turnRadius * 4.0f) * turnRadius) {
                float side = nav->owner->angles.y;
                if (nav->owner->angVel.y > 0.0f) side += lbl_80406F70;
                else side -= lbl_80406F70;
                d = nav->owner->CActor::pos;
                d += Vec3f(sinf(side) * turnRadius, 0.0f, cosf(side) * turnRadius);
                if (LenSqXZ(d - nav->targetPos) < turnRadius * turnRadius) {
                    nav->owner->vel = lbl_803D613C;
                    nav->state = NAVIGATE_TURN;
                    NAV_MOVE_WHILE_TURNING(nav) = 0;
                    return NAVIGATE_UNDER_WAY;
                }
            }
            CSimple__RotateToYAngleRotVel(nav->owner, yaw, nav->turnSpeed, 0.0f, 0.0f);
        }
        if (IsTurning(OWNER(nav))) {
            CMover__MoveForward(nav->owner, OWNER(nav)->moveSpeed);
            nav->speed = OWNER(nav)->moveSpeed;
        } else {
            OWNER(nav)->Floater_v56(&nav->targetPos, 0.0f);
            nav->speed = OWNER(nav)->moveSpeed;
            nav->state = NAVIGATE_STRAIGHT;
        }
        break;
    }
    case NAVIGATE_STRAIGHT:
        if (NAV_TARGET_MOVED(nav)) {
            nav->state = NAVIGATE_CURVE;
        } else if (!OWNER(nav)->movingToPos) {
            nav->owner->vel = lbl_803D613C;
            CSimple__ClearRotateToAngle(nav->owner);
            return NAVIGATE_AT_TARGET;
        }
        break;
    case NAVIGATE_ARRIVED:
        nav->owner->vel = lbl_803D613C;
        CSimple__ClearRotateToAngle(nav->owner);
        return NAVIGATE_AT_TARGET;
    }
    if (LenSqXZ(nav->owner->vel) != 0.0f && MoverNavigator__IsCliffAhead(nav)) {
        CFloater__SetMovingToPos(nav->owner, 0);
        CSimple__ClearRotateToAngle(nav->owner);
        return NAVIGATE_CLIFF;
    }
    return NAVIGATE_UNDER_WAY;
}

// Finds out where to walk now: to the target, ahead of it if it moves (up to a quarter of a second), or, when something is
// in the way, to a point at 45 or 90 degrees beside the straight line.
extern "C" void MoverNavigator__UpdateTarget(MoverNavigator* nav)
{
    if (nav->target) lbl_803D5604 = nav->target->pos + nav->targetAdjust * nav->target->Rot();
    else if (NAV_POINT(nav)) lbl_803D5604 = *NAV_POINT(nav) + nav->targetAdjust;
    else lbl_803D5604 = nav->waypoint + nav->targetAdjust;
    if (nav->target && NAV_LEAD_TARGET(nav) && LenSqXZ(nav->target->vel) > 0.1f * 0.1f) {
        Vec3f v = nav->target->vel;
        SetY(v, 0.0f);
        float seconds = LenXZ(nav->owner->CActor::pos - lbl_803D5604) / OWNER(nav)->moveSpeed;
        seconds = Min(seconds, 0.25f);
        lbl_803D5604 += v * seconds;
    }
    if (NAV_AVOID_OBSTACLES(nav)) {
        CMover* owner = OWNER(nav);
        float distSq = LenSqXZ(owner->CActor::pos - lbl_803D5604);
        if (distSq > 0.1f * 0.1f) {
            float dist = MoverNavigator__ProbeDistance(owner, sqrtf(distSq), nav->radius);
            NAV_PROBED(nav) = 0;
            NAV_BLOCKED(nav) = 0;
            float yaw = Atan2(lbl_803D5604.x - nav->owner->CActor::pos.x, lbl_803D5604.z - nav->owner->CActor::pos.z);
            MoverNavigator__ProbeDirection(nav, yaw, dist, PROBE_AHEAD);
            if (NAV_BLOCKED(nav) & (PROBE_AHEAD * 7)) {
                // Goes round on the side that it faces, or, facing the obstacle, on the side that is free.
                int minusFirst = WrapPi(nav->owner->angles.y - yaw) <= 0.0f;
                if (Abs(WrapPi(nav->owner->angles.y - yaw)) < lbl_80406F88 * 10.0f) {
                    if ((NAV_BLOCKED(nav) & (PROBE_AHEAD * 6)) == PROBE_AHEAD * 2) minusFirst = 1;
                    else if ((NAV_BLOCKED(nav) & (PROBE_AHEAD * 6)) == PROBE_AHEAD * 4) minusFirst = 0;
                }
                F32 angles[4];
                S32 bits[4];
                S32 masks[4];
                if (minusFirst) {
                    angles[0] = -(lbl_80406F88 * 45.0f);
                    angles[1] = lbl_80406F88 * 45.0f;
                    angles[2] = -(lbl_80406F88 * 90.0f);
                    angles[3] = lbl_80406F88 * 90.0f;
                    bits[0] = PROBE_MINUS_45;
                    bits[1] = PROBE_PLUS_45;
                    bits[2] = PROBE_MINUS_90;
                    bits[3] = PROBE_PLUS_90;
                    masks[0] = PROBE_MINUS_45 * 7;
                    masks[1] = PROBE_PLUS_45 * 7;
                    masks[2] = PROBE_MINUS_90 * 7;
                    masks[3] = PROBE_PLUS_90 * 7;
                } else {
                    angles[0] = lbl_80406F88 * 45.0f;
                    angles[1] = -(lbl_80406F88 * 45.0f);
                    angles[2] = lbl_80406F88 * 90.0f;
                    angles[3] = -(lbl_80406F88 * 90.0f);
                    bits[0] = PROBE_PLUS_45;
                    bits[1] = PROBE_MINUS_45;
                    bits[2] = PROBE_PLUS_90;
                    bits[3] = PROBE_MINUS_90;
                    masks[0] = PROBE_PLUS_45 * 7;
                    masks[1] = PROBE_MINUS_45 * 7;
                    masks[2] = PROBE_PLUS_90 * 7;
                    masks[3] = PROBE_MINUS_90 * 7;
                }
                for (int i = 0; i < 4; i++) {
                    if (MoverNavigator__ProbeDirection(nav, yaw + angles[i], dist, bits[i])) {
                        MoverNavigator__SetDetour(nav, yaw + angles[i], dist, bits[i]);
                        NAV_DETOUR_POSITIVE(nav) = angles[i] > 0.0f;
                        return;
                    }
                }
                // Nothing is free: at 90 degrees, on a side where not all three rays are blocked.
                for (int i = 2; i < 4; i++) {
                    if ((NAV_BLOCKED(nav) & masks[i]) != masks[i]) {
                        MoverNavigator__SetDetour(nav, yaw + angles[i], dist, bits[i]);
                        NAV_DETOUR_POSITIVE(nav) = angles[i] > 0.0f;
                        return;
                    }
                }
                MoverNavigator__SetDetour(nav, yaw + angles[2], dist, bits[2]);
                NAV_DETOUR_POSITIVE(nav) = angles[2] > 0.0f;
                return;
            }
        }
    }
    NAV_TARGET_MOVED(nav) = 0;
    if (NAV_DETOUR(nav)) NAV_TARGET_MOVED(nav) = 1;
    NAV_DETOUR(nav) = 0;
    if (OWNER(nav)->moveSpeed != nav->speed) NAV_TARGET_MOVED(nav) = 1;
    Vec3f d = lbl_803D5604 - nav->targetPos;
    if (LenSq(d) > 0.0001f) NAV_TARGET_MOVED(nav) = 1;
    nav->targetPos = lbl_803D5604;
}

// Whether the owner can walk dist far at this yaw. One ray starts half a unit above its position; if that one is free, or
// the owner already faces the obstacle ahead, two more start at its sides. bit is a ProbeBit.
extern "C" int MoverNavigator__ProbeDirection(MoverNavigator* nav, float yaw, float dist, int bit)
{
    Mtx33 rot;
    rot.Ref().SetRotY(yaw);
    Vec3f dir(0.0f, 0.0f, dist);
    dir = dir * rot;
    Vec3f from = nav->owner->CActor::pos;
    from.y += 0.5f;
    int facing = 0;
    if (bit == PROBE_AHEAD) {
        if (Abs(WrapPi(nav->owner->angles.y - yaw)) < lbl_80406F88 * 10.0f) facing = 1;
    }
    gCollision->pool.Rewind();
    LineQuery query;
    query.GetRay().Set(from, dir);
    query.GetRay().SetMode(kRayAny);
    query.SetIgnored(MakeIgnoreList(nav->owner, (CActor*)nav->ignore[0], (CActor*)nav->ignore[1], (CActor*)nav->ignore[2], 0), 0);
    bool hit = Find(gCollision, &query) != 0;
    NAV_PROBED(nav) |= bit;
    if (hit) NAV_BLOCKED(nav) |= bit;
    if (!hit || facing) {
        Vec3f side(((ObbShape*)nav->owner->ActorInterface_v14())->box.hi.x * 1.25f, 0.0f, 0.0f);
        side = side * rot;
        int bits[2];
        float signs[2];
        if (NAV_DETOUR_POSITIVE(nav)) {
            bits[0] = bit << 2;
            bits[1] = bit << 1;
            signs[0] = -1.0f;
            signs[1] = 1.0f;
        } else {
            bits[0] = bit << 1;
            bits[1] = bit << 2;
            signs[0] = 1.0f;
            signs[1] = -1.0f;
        }
        for (int i = 0; i < 2; i++) {
            query.ray.start = from + side * signs[i];
            hit = Find(gCollision, &query) != 0;
            NAV_PROBED(nav) |= bits[i];
            if (hit) {
                NAV_BLOCKED(nav) |= bits[i];
                if (!facing) break;
            }
        }
    }
    if (hit) {
        query.Self()->Destroy(2);
        return 0;
    }
    query.Self()->Destroy(2);
    return 1;
}

// Makes a detour: walks to the point at this yaw and distance from the owner, half a unit up. The last argument is not used.
extern "C" void MoverNavigator__SetDetour(MoverNavigator* nav, float yaw, float dist, int)
{
    Mtx33 rot;
    rot.Ref().SetRotY(yaw);
    Vec3f offset(0.0f, 0.0f, dist);
    offset = offset * rot;
    nav->targetPos = nav->owner->CActor::pos;
    AddY(nav->targetPos, 0.5f);
    nav->targetPos += offset;
    NAV_DETOUR(nav) = 1;
    NAV_TARGET_MOVED(nav) = 1;
}

// Whether a cliff is in front of the owner.
extern "C" int MoverNavigator__IsCliffAhead(MoverNavigator* nav)
{
    Vec3f ahead = nav->probe * nav->owner->rot;
    return MoverNavigator__IsCliffInDirection(nav, &ahead);
}

static inline bool Hits(GroundQuery& query) { return gCollision->Find((CStageEntity*)(void*)&query) != 0; }

// Whether the ground in the direction dir, as far away as probe is long, is missing or lower than the owner can step.
extern "C" int MoverNavigator__IsCliffInDirection(MoverNavigator* nav, const Vec3f* dir)
{
    if (!nav->cliffCheck) return 0;
    Vec3f d = *dir;
    SetY(d, 0.0f);
    d.Normalize();
    CSimple* owner = nav->owner;
    const Vec3f& from = owner->CActor::pos;
    Vec3f ahead = from + d * nav->probe.Length();
    gCollision->pool.Rewind();
    GroundQuery ground;
    ground.Ignore(nav->owner);
    ground.excludeMask = kLayer02000000;
    ground.Above(ahead, 1.0f);
    bool hit = Hits(ground);
    int cliff = 0;
    if (!hit || ahead.y - ground.ray.end.y > OWNER(nav)->stepUpHeight) cliff = 1;
    ground.Destroy(2);
    return cliff;
}

// How far to look for obstacles: dist and a margin for the length of the owner, without the radius, at most 4.
extern "C" float MoverNavigator__ProbeDistance(CSimple* actor, float dist, float radius)
{
    float reach = dist;
    reach += ((ObbShape*)actor->ActorInterface_v14())->box.hi.z * 1.25f;
    reach -= radius;
    if (reach > 4.0f) reach = 4.0f;
    return reach;
}

// Collects the actors that the rays ignore: the target, then the ones in auxIgnore. The rest of the list is 0.
extern "C" void Mover__CompactStateList(MoverNavigator* nav)
{
    int count = 0;
    if (nav->target) {
        nav->ignore[0] = nav->target;
        count = 1;
    }
    for (int i = 0; i < 2; i++) {
        CActor* actor = nav->auxIgnore[i];
        if (actor && actor != nav->target) nav->ignore[count++] = actor;
    }
    for (; count < 3; count++) nav->ignore[count] = 0;
}

// Saves or restores the whole navigator. The record holds the save keys of the owner and the target.
extern "C" int MoverNavigator__Serialize(MoverNavigator* nav, MoverNavigator* record, int save)
{
    if (save) {
        *record = *nav;
        *(U32*)&record->owner = nav->owner->saveKey;
        CActor* target = nav->target;
        if (target) *(U32*)&record->target = target->saveKey;
    } else {
        *nav = *record;
        nav->owner = (CSimple*)CActorMgr__FindBySaveKey(*(S32*)&nav->owner);
        nav->target = (CActor*)CActorMgr__FindBySaveKey(*(S32*)&nav->target);
    }
}
