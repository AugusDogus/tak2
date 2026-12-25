// CMover, the actor that walks and falls: construction, setup from the level settings, the first look for the ground, and jumps.
#define OWNS_801E16EC
#include "game/functions.h"
#include "game/floater.h"
#include "game/model.h"
#include "game/query.h"
#include "game/script.h"

struct PropertyStream;

// A bone that the game turns by itself.
struct ControlSurface {
    GP(Bone) bone;
    Mtx44 rest;                     // 0x04

    ControlSurface(const char* boneName, Skeleton* skeleton);
    ~ControlSurface();
};
SIZE_CHECK(ControlSurface, 0x44);

// ts_Actor::scriptFlags, tells the scripts that the mover stands on the ground.
enum { kScriptOnGround = 0x10000000 };

// FloaterMove::axes
enum { kAxisX = 1, kAxisY = 2, kAxisZ = 4 };

#define NO_FLOAT 3.39e38f           // what Attr__ReadFloat gives for a missing value
#define NO_GROUND (-100000.0f)

extern "C" {
extern PropertyStream gAttrReader;
extern U32 moverLayer asm("lbl_80405BDC");      // kLayer01000000, as a plain number

void fn_801E1DFC(PropertyStream* reader);
void AttribReader_BeginSection(PropertyStream* reader, const char* section);
float Attr__ReadFloat(PropertyStream* reader, const char* key, const char* otherKey);
int CFloater__MoveToPosOnAxes(CFloater* self, Vec3f* to, float seconds, int axes);
void CMover__SetStepUpHeight(CMover* self, float height);
}

// ballistic.active is cleared before the array is made, probably by a constructor of BallisticPath.
CMover::CMover() : CFloater(kClass_Mover[0]), defaultGravity((ballistic.active = 0, -9.8f)), unk_5A4(8) {
    riderBone = 0;
    rider = 0;
    seatOffset.Set(0.0f, 0.0f, 0.0f);
    oldBallistic = ballistic.active;
    mount = 0;
    ignoreSupport = 0;
    navigator = 0;
    pushHint = 0;
    limitBallisticRange = 0;
}

CMover::CMover(const TypeId& id) : CFloater(id), defaultGravity((ballistic.active = 0, -9.8f)), unk_5A4(8) {
    riderBone = 0;
    rider = 0;
    seatOffset.Set(0.0f, 0.0f, 0.0f);
    oldBallistic = ballistic.active;
    mount = 0;
    ignoreSupport = 0;
    navigator = 0;
    pushHint = 0;
    limitBallisticRange = 0;
}

CMover::~CMover() {
    if (riderBone) delete riderBone;
    if (navigator) delete navigator;
}

int CMover::Simple_v45() {
    if (!CFloater::Simple_v45()) return 0;
    activeLOD = 2;
    onGround = 0;
    category.v |= moverLayer;
    ts->scriptFlags &= ~kScriptOnGround;
    gravity = defaultGravity;
    ballistic.active = 0;
    oldBallistic = 0;
    attachment = 0;
    if (hasAttributes) {
        fn_801E1DFC(&gAttrReader);
        AttribReader_BeginSection(&gAttrReader, "mover_info");
        float height = Attr__ReadFloat(&gAttrReader, "mover_step_up", "stepup_height");
        if (height != NO_FLOAT) CMover__SetStepUpHeight(this, height);
    } else {
        CMover__SetStepUpHeight(this, 0.0f);
    }
    riderBone = new ControlSurface("riderbone", ts->skeleton);
    if (!riderBone->bone) {
        if (riderBone) delete riderBone;
        riderBone = 0;
    }
    friction = 2.0f;
    groundSurface = -1;
    frictionEnabled = 1;
    density = 0.5f;
    percentSubmerged = 0.0f;
    unk_5A4.Clear();
    allowDisplace = 1;
    ignoreGroundCol = 0;
    keepAwayFromWall = 0;
    noCliffFalls = 0;
    positionLocked = 0;
    planeFitAlwaysVertical = 0;
    playerDisplace = 0;
    pushedHint = 0;
    noDisplace = 0;
    return 1;
}

static inline void SetOnGround(CMover* self, int on) {
    self->onGround = on;
    if (on) self->ts->scriptFlags |= kScriptOnGround;
    else self->ts->scriptFlags &= ~kScriptOnGround;
}

static inline void SetHeight(CMover* self, float y) {
    SetY(self->CActor::pos, y);
    self->UpdateObbCenter();
}

// Looks for the ground from 0.25 above the mover down. The mover is lifted when it is below the ground, and falls when it is
// more than 0.1 above it.
void CMover::Simple_v46() {
    CSimple::Simple_v46();
    if (Simple_v54()) return;
    CQueryXZ query;
    query.includeMask = kLayerC0000000;
    query.Above(CActor::pos, 0.25f);
    SetOnGround(this, CastQuery(&query) != 0);
    if (onGround) {
        float height = Y(CActor::pos);
        float ground = query.end.y;
        if (height < ground) {
            SetHeight(this, ground);
            groundY = Y(CActor::pos);
        } else if (Y(CActor::pos) > ground + 0.1f) {
            SetOnGround(this, 0);
            groundY = Y(CActor::pos);
        }
    } else {
        groundY = NO_GROUND;
    }
}

static inline void SetBounds(ObbShape& shape, const Aabb& box) {
    shape.box.lo = box.lo;
    shape.box.hi = box.hi;
    shape.radius = shape.box.hi.Length();
    { Vec3f u, v, w; }              // unused, the original has their space on the stack
}

extern "C" {
// Raises the bottom of the collision box to the height of the steps that the mover climbs. The top stays where it is.
void CMover__SetStepUpHeight(CMover* self, float height) {
    self->stepUpHeight = height;
    Aabb bounds;
    ObbShape* shape = &self->box;
    bounds.hi = shape->box.hi;
    Vec3f* center = &self->obbCenterLocal;
    float up = (height - (center->y - bounds.hi.y)) * 0.5f;
    bounds.hi.y -= up;
    bounds.lo = -bounds.hi;
    SetBounds(*shape, bounds);
    center->y += up;
}

// Starts a jump to a point with the given upward speed. Returns 0 if that speed does not reach the height of the point.
int CMover__JumpTo(CMover* self, Vec3f* target, float speedUp) {
    Vec3f* vel = &self->vel;
    vel->y = speedUp;
    MathUtil__StartBallisticPathTo(&self->ballistic, &self->CActor::pos, target, vel, 0, 0, self->gravity);
    self->oldBallistic = self->ballistic.active;
    CSimple__UpdateCollisionMask(self);
    return self->oldBallistic;
}
}

// A mover that falls freely wakes up at once.
void CMover::Simple_v50() {
    if (!onGround) {
        int canMove = 0;
        if (!Simple_v54()) canMove = carrier == 0;
        if (canMove && gravity < 0.0f && percentSubmerged == 0.0f && !followingPath) {
            if (!envActiveLocked) {
                envActive = 1;
                CSimple__UpdateCollisionMask(this);
            }
            return;
        }
    }
    CSimple::Simple_v50();
}

// With gravity the move leaves the height alone.
int CMover::Floater_v56(Vec3f* to, F32 seconds) {
    if (gravity < 0.0f) return CFloater__MoveToPosOnAxes(this, to, seconds, kAxisX | kAxisZ);
    return CFloater::Floater_v56(to, seconds);
}

void CMover::Actor_v14() {
    CSimple::Actor_v14();
    if (envActive) {
        CActor* standsOn = (CActor*)CProtagonist__GetParent(this);
        int now = ballistic.active;
        int before = oldBallistic;
        support = standsOn;
        if (before != now) {
            oldBallistic = now;
            CSimple__UpdateCollisionMask(this);
        }
    }
}

void CMover::Protagonist_v25(F32 dt) {
    if (envActive) {
        CFloater::Protagonist_v25(dt);
        landingEventPending = 0;
    }
}
