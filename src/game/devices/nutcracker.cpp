// CNutcracker, the throne that slides down a path with an avatar: its speed, its direction and the place of the rider.
#define OWNS_800F0B7C
#include "game/functions.h"
#include "math/geom.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/entity.h"
#include "game/model.h"
#include "game/path.h"

// CMover::riderBone, only the member that is used here.
struct ControlSurface {
    GP(Bone) bone;
};

// Events
enum {
    kEventRideStarts = 0x20012,
    kEventRideEnds = 0x20013,
    kEventReset = 0x1002C
};

extern "C" {
extern char gAttrReader[];
PathManager* GetPathManager() asm("GetPathMgr");

void CNutcracker__ResetToStart(CNutcracker* self);
void CNutcracker__UpdateRotation(CNutcracker* self);
}

static inline int FollowsPath(const PathFollower& follower) {
    int follows = 0;
    if (follower.path) follows = 1;
    return follows;
}

static inline float PathDistance(const PathFollower& follower) { return follower.distance; }

// The input of the rider, 0 without one.
static inline ControllerMap* Controls(CNutcracker* self) { return (ControllerMap*)self->ridePad; }

// As Clamp, but changes its own copy of the value; the code needs this form.
static inline float ClampVar(float v, float lo, float hi) {
    if (v < lo) v = lo;
    else if (v > hi) v = hi;
    return v;
}

CNutcracker::CNutcracker() : CMover(kClass_Nutcracker[0]) {
    for (int i = 0; i < 4; i++) {}          // nothing left in the loop
}

int CNutcracker::Simple_v45() {
    if (!CMover::Simple_v45()) return 0;
    char surface[] = "throne";
    surfaceType = SurfaceType__ResolveKineticName((char*)gSurfaces, surface, -1, sizeof(surface));
    startHeading = Atan2(rot.m[6], rot.m[8]);
    {
        float scaleX, scaleY, scaleZ, shearX, shearY, shearZ;
        Matrix__Decompose(&riderBone->bone->def->bind, &mountRotation, &mountPosition, &scaleX, &scaleY, &scaleZ, &shearX, &shearY, &shearZ);
    }
    EventHandler& handler = *this;
    CEventDispatcher__Register((char*)&gEvents, (char*)&handler, EVENT_TO_ACTORS);
    ridden = 0;
    ridePad = 0;
    unk_670 = 0.0f;
    unk_658 = 0;
    unk_678 = 0.0f;
    ZeroVec(unk_630);
    startPosition = CActor::pos;
    unk_660 = 0;
    CSimple__AddShadow(this, 0.75f, 0.75f);
    if (!envActiveLocked) {
        envActive = 1;
        CSimple__UpdateCollisionMask(this);
    }
    int onPath = FollowsPath(*this);
    gravity = 0.0f;
    followingPath = onPath;
    CNutcracker__ResetToStart(this);
    Vec3f tangent = path->GetTangentAtDistance(PathDistance(*this));
    Matrix3__FromUnitDirection(&rot, &tangent, 2, 1, 1);
    char* guide = Attr__ReadString(gAttrReader, "ai_parameter1_value", "ai_parameter1_value");
    if (guide) guidePath = (Path*)PathManager__FindPath(GetPathManager(), guide, -1);
    if (guidePath) {
        guideRatio = CPath__GetLength(guidePath) / CPath__GetLength(path);
    } else {
        CActor__MarkForDeath(this, 0.0f);
        guideRatio = 1.0f;
    }
    CSimple__SetBoxSizeX(this, 0.5f);
    CSimple__SetBoxSizeY(this, 0.5f);
    CSimple__SetBoxSizeZ(this, 0.5f);
    released = 0;
    unk_6A8 = 0.0f;
    startSpeed = 4.0f;
    uphillGain = 0.3f;
    downhillGain = 0.3f;
    speedKept = 1.0f;
    unk_6C8 = 0.6f;
    minSpeed = 3.5f;
    maxSpeed = 23.0f;
    brakeGain = 5.0f;
    accelerationGain = 1.5f;
    unk_6DC = 0.0f;
    startRotation.Assign(rot);
    steering = 0.5f;
    lean = 0.5f;
    unk_690 = 0;
    emitter = 0;
    Actor_v11(1);
    CSimple__HideShadow(this, 1);
    return 1;
}

void CNutcracker::HandleEvent(int id, void* data, CActor* sender) {
    if (id == kEventReset) resetting = 1;
}

extern "C" {

// The avatar with these controls sits down: the ride starts.
void CNutcracker__StartRide(CNutcracker* self, ControllerMap* controls) {
    self->ridePad = (InputDevice*)controls;
    self->steering = 0.5f;
    self->lean = 0.5f;
    self->ridden = 1;
    self->unk_690 = 0;
    self->moveSpeed = self->startSpeed;
    self->PathFollower_v16(self->startSpeed);
    self->PathFollower_v16(self->startSpeed);
    self->startRotation.Assign(self->rot);
    CProtagonist__DisableCollision(self);                      // it moves without collision during the ride
    self->resetting = 0;
    CEventDispatcher__Send((char*)&gEvents, kEventRideStarts, 0, self, 0);
    self->emitter = (U32)ParticleEmitter__Create("Zipline_Planet", &self->CActor::pos, 0, 0, 0, 0, 0, 0, -1);
}

// The avatar gets off: the throne goes back to the start.
void CNutcracker__EndRide(CNutcracker* self) {
    self->ridePad = 0;
    self->ridden = 0;
    self->resetting = 1;
    CEventDispatcher__Send((char*)&gEvents, kEventRideEnds, 0, self, 0);
    CProtagonist__EnableCollision(self);
    if (self->emitter) {
        ParticleEmitter__Kill((void*)self->emitter);
        self->emitter = 0;
    }
    CNutcracker__ResetToStart(self);
}

}

// The speed grows downhill and shrinks uphill. The stick adds to it for one frame, until the rider lets go.
void CNutcracker::Actor_v14() {
    if (resetting) {
        resetTime += gTime.dt;
        if (resetTime > 0.5f) CNutcracker__ResetToStart(this);
    }
    if (ridden) {
        Vec3f up(0.0f, 1.0f, 0.0f);
        Vec3f forward, side;
        forward = rot.Row(2);
        side = rot.Row(0);
        float down = -Dot(forward, up);
        if (down > 0.0f) rideSpeed = (rideSpeed + down * downhillGain) * speedKept;
        else rideSpeed = (rideSpeed + down * uphillGain) * speedKept;
        rideSpeed = Clamp(rideSpeed, minSpeed, maxSpeed);
        CNutcracker__UpdateRotation(this);
        if (ridePad && !released) {
            Approach(steering, ClampVar(Controls(this)->stickY * -0.5f + 0.5f, 0.1f, 1.0f), gTime.dt * 2.0f);
            Approach(lean, Clamp(Dot(side, Unit(vel)) * 30.0f, -1.0f, 1.0f) * 0.5f + 0.5f, gTime.dt * 1.4f);
            speedChange = Controls(this)->stickY;
            if (speedChange < 0.0f) speedChange *= brakeGain;
            else if (speedChange > 0.0f) speedChange *= accelerationGain;
            if (rideSpeed + speedChange < 1.0f) speedChange = 0.0f;
            if (ControllerMap__IsPressed(ridePad, 0, 1)) released = 1;
        }
        lastSpeed = rideSpeed;
        moveSpeed = rideSpeed + speedChange;
        PathFollower_v16(moveSpeed);
        PathFollower_v15(rideSpeed + speedChange);
        speedChange = 0.0f;
    }
}

// The ride ends 5 units before the end of the path.
void CNutcracker::Actor_v16() {
    float end = CPath__GetLength(path) - 5.0f;
    if (startDistance >= end) resetting = 1;
    CActor::Actor_v16();
}

void CNutcracker::Mover_v59(Vec3f* out) { *out = mountPosition * rot + CActor::pos; }

void CNutcracker::Mover_v60(Mtx33* out) { out->Assign(mountRotation * rot); }

extern "C" {

// Puts the throne back to the start of its path, at rest.
void CNutcracker__ResetToStart(CNutcracker* self) {
    self->PathFollower_v12(0.0f);
    self->moveSpeed = 0.0f;
    self->PathFollower_v16(0.0f);
    self->PathFollower_v15(0.0f);
    self->resetting = 0;
    self->rideSpeed = 0.0f;
    self->startDistance = 0.0f;
    self->resetTime = 0.0f;
    self->speedChange = 0.0f;
    self->lastSpeed = 0.0f;
    self->rot.SetRow(0, self->startRotation.Row(0));
    self->rot.SetRow(1, self->startRotation.Row(1));
    self->rot.SetRow(2, self->startRotation.Row(2));
}

// Turns the throne: up is the tangent of its own path at this distance, and it faces the point of the guide path that is
// as far along. Keeps the old rotation when that point is below or the new side axis points down.
void CNutcracker__UpdateRotation(CNutcracker* self) {
    ZeroVec(self->angVel);
    float distance = self->distance;
    self->startDistance = distance;
    Vec3f up = self->path->GetTangentAtDistance(distance);
    Vec3f oldSide;
    oldSide = self->rot.Row(0);
    Vec3f target = self->guidePath->EvaluateAtDistance(Clamp(self->startDistance * self->guideRatio, 0.0f, CPath__GetLength(self->guidePath)));
    Vec3f toTarget = target - self->CActor::pos;
    if (toTarget.y < 0.0f) return;
    NormFast(toTarget);
    Vec3f side = Cross(up, toTarget);
    NormFast(side);
    if (Dot(side, oldSide) < 0.0f) side *= -1.0f;
    Vec3f forward = Cross(up, side);
    if (side.y < 0.0f) return;
    self->rot.SetRow(0, Unit(side));
    self->rot.SetRow(1, Unit(forward));
    self->rot.SetRow(2, Unit(up));
}

}
