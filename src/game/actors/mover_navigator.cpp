// MoverNavigator: walks a mover to an actor or a point, around obstacles and not over cliffs (Mover__InitNavigate, Mover__Navigate).
#include "game/functions.h"
#include "game/floater.h"
#include "game/query.h"

extern "C" {
extern Vec3f lbl_803D5604;              // where the navigator that runs now wants to go
extern Vec3f lbl_803D613C;              // zero

extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B70[], lbl_80384B20[];   // the last two: CQueryLine, CQueryXZ
extern char lbl_80344E68[], lbl_80344E50[];     // vtables of SingleShapeInterface and PooledListChunk

IgnoreList* MakeIgnoreList(CActor*, ...) asm("CCollisionMgr__MakeIgnoreList");    // the actors up to the first 0
}

// The owner is always a mover.
#define OWNER(nav) ((CMover*)(CSimple*)(nav)->owner)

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
    nav->targetPoint = 0;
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
    nav->targetPoint = 0;
    ZeroVec(nav->targetAdjust);
    nav->targetPos.Set(x, 0.0f, z);
    Mover__CompactStateList(nav);
    nav->stopAtRadius = stopAtRadius;
    nav->snapToRadius = snapToRadius;
    nav->radius = radius;
    nav->avoidObstacles = 0;
    nav->radiusSq = radius * radius;
    MoverNavigator__UpdateTarget(nav);
    OWNER(nav)->moveSpeed = speed;
    nav->speed = OWNER(nav)->moveSpeed;
    nav->turnSpeed = turnSpeed;
    nav->moveAnim = moveAnim;
    nav->turnRightAnim = turnRightAnim;
    nav->turnLeftAnim = turnLeftAnim;
    nav->moveWhileTurning = moveWhileTurning;
    nav->avoidObstacles = avoidObstacles;
    nav->leadTarget = leadTarget;
    nav->cliffCheck = 1;
    memset(nav->auxIgnore, 0, sizeof(nav->auxIgnore));
    nav->state = NAVIGATE_TURN;
    const Vec3f& goal = nav->waypoint;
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
            if (nav->snapToRadius && distSq < nav->radiusSq) {
                float yaw = Atan2(lbl_803D5604.x - nav->owner->CActor::pos.x, lbl_803D5604.z - nav->owner->CActor::pos.Ref().z);
                float s = sinf(yaw);
                float c = cosf(yaw);
                nav->owner->CActor::pos.x = lbl_803D5604.x - s * nav->radius;
                nav->owner->CActor::pos.z = lbl_803D5604.z - c * nav->radius;
            }
            if (nav->stopAtRadius) {
                CFloater__SetMovingToPos((CFloater*)nav->owner, 0);
                CSimple__ClearRotateToAngle(nav->owner);
            }
            return NAVIGATE_IN_RADIUS;
        }
    }
    if (LenSqXZ(nav->owner->vel) != 0.0f && MoverNavigator__IsCliffAhead(nav)) {
        CFloater__SetMovingToPos((CFloater*)nav->owner, 0);
        CSimple__ClearRotateToAngle(nav->owner);
        return NAVIGATE_CLIFF;
    }
    float yaw;
    switch (nav->state) {
    case NAVIGATE_TURN: {
        yaw = Atan2(nav->waypoint.x - nav->owner->CActor::pos.x, nav->waypoint.z - nav->owner->CActor::pos.z);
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
            if (nav->moveWhileTurning) {
                nav->state = NAVIGATE_START;
                CMover__MoveForward((CMover*)nav->owner, OWNER(nav)->moveSpeed);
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
            CMover__MoveForward((CMover*)nav->owner, OWNER(nav)->moveSpeed);
            nav->speed = OWNER(nav)->moveSpeed;
            nav->state = NAVIGATE_CURVE;
        } else {
            OWNER(nav)->Floater_v56(&nav->waypoint, 0.0f);
            nav->speed = OWNER(nav)->moveSpeed;
            nav->state = NAVIGATE_STRAIGHT;
        }
        if (nav->moveAnim != -1) CActor__StartAnimation(nav->owner, (U16)nav->moveAnim, 1, 0, 0);
        break;
    case NAVIGATE_CURVE: {
        Vec3f& goal = nav->waypoint;
        yaw = Atan2(goal.x - nav->owner->CActor::pos.x, goal.z - nav->owner->CActor::pos.z);
        if (Abs(WrapPi(yaw - nav->owner->angles.y)) < lbl_80406F88 * 5.0f) {
            CSimple__SetAngleY(nav->owner, yaw);
            CSimple__ClearRotateToAngle(nav->owner);
        } else if (nav->waypointMoved) {
            CSimple__RotateToYAngleRotVel(nav->owner, yaw, nav->turnSpeed, 0.0f, 0.0f);
        } else {
            // A point inside the turning circle cannot be reached: stop and turn on the spot.
            float turnRadius = OWNER(nav)->moveSpeed / nav->turnSpeed;
            Vec3f d = nav->owner->CActor::pos - nav->waypoint;
            if (LenSqXZ(d) < (turnRadius * 4.0f) * turnRadius) {
                float side = nav->owner->angles.y;
                if (nav->owner->angVel.y > 0.0f) side += lbl_80406F70;
                else side -= lbl_80406F70;
                d = nav->owner->CActor::pos;
                d += Vec3f(sinf(side) * turnRadius, 0.0f, cosf(side) * turnRadius);
                if (LenSqXZ(d - nav->waypoint) < turnRadius * turnRadius) {
                    nav->owner->vel = lbl_803D613C;
                    nav->state = NAVIGATE_TURN;
                    nav->moveWhileTurning = 0;
                    return NAVIGATE_UNDER_WAY;
                }
            }
            CSimple__RotateToYAngleRotVel(nav->owner, yaw, nav->turnSpeed, 0.0f, 0.0f);
        }
        if (IsTurning(OWNER(nav))) {
            CMover__MoveForward((CMover*)nav->owner, OWNER(nav)->moveSpeed);
            nav->speed = OWNER(nav)->moveSpeed;
        } else {
            OWNER(nav)->Floater_v56(&nav->waypoint, 0.0f);
            nav->speed = OWNER(nav)->moveSpeed;
            nav->state = NAVIGATE_STRAIGHT;
        }
        break;
    }
    case NAVIGATE_STRAIGHT:
        if (nav->waypointMoved) {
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
        CFloater__SetMovingToPos((CFloater*)nav->owner, 0);
        CSimple__ClearRotateToAngle(nav->owner);
        return NAVIGATE_CLIFF;
    }
    return NAVIGATE_UNDER_WAY;
}

// Finds the waypoint, where to walk now: to the target, ahead of it if it moves (up to a quarter of a second), or, when something is
// in the way, to a point at 45 or 90 degrees beside the straight line.
extern "C" void MoverNavigator__UpdateTarget(MoverNavigator* nav)
{
    if (nav->target) lbl_803D5604 = nav->target->pos + nav->targetAdjust * nav->target->Rot();
    else if (nav->targetPoint) lbl_803D5604 = *nav->targetPoint + nav->targetAdjust;
    else lbl_803D5604 = nav->targetPos + nav->targetAdjust;
    if (nav->target && nav->leadTarget && LenSqXZ(nav->target->vel) > 0.1f * 0.1f) {
        Vec3f v = nav->target->vel;
        SetY(v, 0.0f);
        float seconds = LenXZ(nav->owner->CActor::pos - lbl_803D5604) / OWNER(nav)->moveSpeed;
        seconds = Min(seconds, 0.25f);
        lbl_803D5604 += v * seconds;
    }
    if (nav->avoidObstacles) {
        CMover* owner = OWNER(nav);
        float distSq = LenSqXZ(owner->CActor::pos - lbl_803D5604);
        if (distSq > 0.1f * 0.1f) {
            float dist = MoverNavigator__ProbeDistance(owner, sqrtf(distSq), nav->radius);
            nav->probed = 0;
            nav->blocked = 0;
            float yaw = Atan2(lbl_803D5604.x - nav->owner->CActor::pos.x, lbl_803D5604.z - nav->owner->CActor::pos.z);
            MoverNavigator__ProbeDirection(nav, yaw, dist, PROBE_AHEAD);
            if (nav->blocked & (PROBE_AHEAD * 7)) {
                // Goes round on the side that it faces, or, facing the obstacle, on the side that is free.
                int minusFirst = WrapPi(nav->owner->angles.y - yaw) <= 0.0f;
                if (Abs(WrapPi(nav->owner->angles.y - yaw)) < lbl_80406F88 * 10.0f) {
                    if ((nav->blocked & (PROBE_AHEAD * 6)) == PROBE_AHEAD * 2) minusFirst = 1;
                    else if ((nav->blocked & (PROBE_AHEAD * 6)) == PROBE_AHEAD * 4) minusFirst = 0;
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
                        nav->detourPositive = angles[i] > 0.0f;
                        return;
                    }
                }
                // Nothing is free: at 90 degrees, on a side where not all three rays are blocked.
                for (int i = 2; i < 4; i++) {
                    if ((nav->blocked & masks[i]) != masks[i]) {
                        MoverNavigator__SetDetour(nav, yaw + angles[i], dist, bits[i]);
                        nav->detourPositive = angles[i] > 0.0f;
                        return;
                    }
                }
                MoverNavigator__SetDetour(nav, yaw + angles[2], dist, bits[2]);
                nav->detourPositive = angles[2] > 0.0f;
                return;
            }
        }
    }
    nav->waypointMoved = 0;
    if (nav->detour) nav->waypointMoved = 1;
    nav->detour = 0;
    if (OWNER(nav)->moveSpeed != nav->speed) nav->waypointMoved = 1;
    Vec3f d = lbl_803D5604 - nav->waypoint;
    if (LenSq(d) > 0.0001f) nav->waypointMoved = 1;
    nav->waypoint = lbl_803D5604;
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
    CQueryLine query;
    query.GetRay().Set(from, dir);
    query.GetRay().SetMode(kRayAny);
    query.SetIgnored(MakeIgnoreList(nav->owner, (CActor*)nav->ignore[0], (CActor*)nav->ignore[1], (CActor*)nav->ignore[2], 0), 0);
    bool hit = gCollision->Find(&query) != 0;
    nav->probed |= bit;
    if (hit) nav->blocked |= bit;
    if (!hit || facing) {
        Vec3f side(((ObbShape*)nav->owner->ActorInterface_v14())->box.hi.x * 1.25f, 0.0f, 0.0f);
        side = side * rot;
        int bits[2];
        float signs[2];
        if (nav->detourPositive) {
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
            hit = gCollision->Find(&query) != 0;
            nav->probed |= bits[i];
            if (hit) {
                nav->blocked |= bits[i];
                if (!facing) break;
            }
        }
    }
    if (hit) {
        return 0;
    }
    return 1;
}

// Makes a detour: the waypoint is at this yaw and distance from the owner, half a unit up. The last argument is not used.
extern "C" void MoverNavigator__SetDetour(MoverNavigator* nav, float yaw, float dist, int)
{
    Mtx33 rot;
    rot.Ref().SetRotY(yaw);
    Vec3f offset(0.0f, 0.0f, dist);
    offset = offset * rot;
    nav->waypoint = nav->owner->CActor::pos;
    AddY(nav->waypoint, 0.5f);
    nav->waypoint += offset;
    nav->detour = 1;
    nav->waypointMoved = 1;
}

// Whether a cliff is in front of the owner.
extern "C" int MoverNavigator__IsCliffAhead(MoverNavigator* nav)
{
    Vec3f ahead = nav->probe * nav->owner->rot;
    return MoverNavigator__IsCliffInDirection(nav, &ahead);
}

static inline bool Hits(CQueryXZ& query) { return gCollision->Find(&query) != 0; }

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
    CQueryXZ ground;
    ground.Ignore(nav->owner);
    ground.excludeMask = kLayer02000000;
    ground.Above(ahead, 1.0f);
    bool hit = Hits(ground);
    int cliff = 0;
    if (!hit || ahead.y - ground.end.y > OWNER(nav)->stepUpHeight) cliff = 1;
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
