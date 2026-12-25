// Riding on a creature or driving a catapult: the state that runs while the avatar sits on its mount, from the input
// handlers to getting off, and the search for a creature to get on.
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/query.h"
#include "game/world.h"
#include "game/inline/avatar_helpers.h"

typedef AvatarRideState RideState;

// Animations of the avatar. The low byte is the variant.
enum {
    ANIM_GET_OFF = 0x300,
    ANIM_CREATURE_BUSY = 0x1400,            // of the creature: it cannot be steered
    ANIM_THROWN_OFF = 0x1B00,
    ANIM_RIDE = 0x2900,
    ANIM_RIDE_LEAN = 0x2A00,                // the stick chooses the frame
    ANIM_RIDE_ACTION = 0x2B00
};

// Hint numbers
enum {
    HINT_MOUNT_RHINO = 1,
    HINT_LEAVE_CATAPULT = 0x2A
};

// What CMover__AvoidPit finds around a creature: a wall, a missing ground or water in five directions, and corners of the box
// without ground below.
enum {
    PROBE_MINUS_60 = 0x1,
    PROBE_MINUS_30 = 0x2,
    PROBE_AHEAD = 0x4,
    PROBE_PLUS_30 = 0x8,
    PROBE_PLUS_60 = 0x10,
    PROBE_FRONT = PROBE_MINUS_30 | PROBE_AHEAD | PROBE_PLUS_30,
    PROBE_NO_GROUND_A = 0x20,
    PROBE_NO_GROUND_B = 0x40
};

extern "C" {
extern Vec3f kZeroVector;              // zero
void SetNoCollide(CAvatar* avatar, CActor* other) asm("CAvatar__SetNoCollideActor");
FollowCamera* FindCamera(CameraStack* stack, int type) asm("CameraStack__Find");
void SendEvent_RideState2(CEventDispatcher* events, int id, void* data, void* sender, EventHandler* to) asm("CEventDispatcher__Send");
}

static inline int AnimClass(CActor* actor) { return ts_GetCurrentScript(actor->ts, TS_THREAD_ANIM) & ANIM_CLASS_MASK; }
static inline FollowCamera* RideCamera(CCameraMgr* cameras) { return FindCamera(&cameras->stack, kFollowCam); }
static inline RigidBodyInterface& Body(CCatapult* catapult) { return *catapult; }
static inline void ClearCategory(CActor* actor, const Flags& layers) { actor->category &= ~layers; }
static inline float ToRad(float degrees) { return kDegToRad * degrees; }
static inline Vec3f& Pos(CMover* mover) { return mover->CActor::pos; }

// Leaves the state. The avatar gets off if it still has a mount.
void AvatarRideState::End()
{
    CAvatar__StopOverlayAnimation(avatar, -1);
    FollowCamera__ClearFlags(RideCamera(gCameraMgr), kFollowSwingBehind);
    HintTable__Clear(&gGame->hints);
    if (mode->mount) AvatarRideState__Dismount(this);
}

extern "C" {
// Jumps off. The avatar keeps the velocity of the mount, or gets 7 (from a boar 5.5) forward if it was slower than 2.
// It starts one unit further that way unless something is in front. Does nothing in a catapult that may not be left, on a
// phoenix and on creature 15.
void AvatarRideState__JumpOff(RideState* self)
{
    RayHit hit;
    CQueryLine query;
    Segment ahead;
    if (!self->mode->mount || (AvatarModeMount__IsCatapult(self->mode) && !self->avatar->canLeaveCatapult) ||
        (AvatarModeMount__IsMover(self->mode) && (CAvatar__GetMount(self->mode)->actorType == ACTOR_PHOENIX ||
                                       CAvatar__GetMount(self->mode)->actorType == ACTOR_TYPE_15)))
        return;
    CAvatar__StartAnimation(self->avatar, ANIM_GET_OFF, 1, 1, 0, 1);
    float speed = 7.0f;
    Vec3f vel, forward;
    if (AvatarModeMount__IsMover(self->mode)) {
        vel = CAvatar__GetMount(self->mode)->vel;
        forward = CAvatar__GetMount(self->mode)->rot.Fwd();
        if (CAvatar__GetMount(self->mode)->actorType == ACTOR_BOAR) speed = 5.5f;
    } else {
        vel = AvatarModeMount__GetCatapult(self->mode)->CRigidBody::state.vel;
        forward = AvatarModeMount__GetCatapult(self->mode)->rot.Fwd();
    }
    if (self->speed < 2.0f) {
        vel = forward;
        vel.Normalize();
        vel *= speed;
        SetY(vel, 2.0f);
    }
    self->avatar->vel = vel;
    AddY(self->avatar->vel, 2.0f);
    AddY(self->avatar->pos, 1.0f);
    query.GetRay().SetMode(kRayNearest);
    query.Ignore(self->mode->mount);
    vel.Normalize();
    ahead.a = self->avatar->pos;
    ahead.b = self->avatar->pos + vel * 1.5f;
    query.GetRay().SetSegment(ahead.a, ahead.b);
    if (!hit.Fill(query.GetRay(), gCollision->Find(&query))) self->avatar->pos += vel * 1.0f;
    S32 control = 1;
    self->avatar->control->Set(&control);
    AvatarRideState__Dismount(self);
}

// X button: jumps off a creature, but not out of a catapult.
void AvatarRideState__JumpOffCreature(RideState* self)
{
    if (!AvatarModeMount__IsCatapult(self->mode)) AvatarRideState__JumpOff(self);
}

// A button: sends event 0x18 to the mount. A boar is also left, but not in the first half second.
void AvatarRideState__SendEvent18(RideState* self)
{
    if (!self->mode->mount) return;
    SendEvent_RideState2(&gEvents, EVENT_TO_ACTORS | 0x18, 0, self, AvatarModeMount__GetMountEventHandler(self->mode));
    if (!CAvatar__GetMount(self->mode)) return;
    if (CAvatar__GetMount(self->mode)->actorType != ACTOR_BOAR) return;
    if (gTime.prevTime >= self->startTime + 0.5f) AvatarRideState__JumpOff(self);
}

// B button: sends event 0x6C, the action of the mount. On a boar or a rhino the avatar plays an animation too.
void AvatarRideState__MountAction(RideState* self)
{
    if (!self->mode->mount) return;
    if (self->hasActionAnimation) {
        int anim = (S16)ts_GetCurrentScript(self->avatar->ts, TS_THREAD_ANIM);
        if ((anim & ~0xFF) == ANIM_RIDE_ACTION) return;
        self->lean = 0.4f;
        CAvatar__StartAnimation(self->avatar, ANIM_RIDE_ACTION, 1, 1, 0, 1);
        self->inAction = 1;
        SendEvent_RideState2(&gEvents, EVENT_TO_ACTORS | 0x6C, 0, self, AvatarModeMount__GetMountEventHandler(self->mode));
        if (CAvatar__GetMount(self->mode) && CAvatar__GetMount(self->mode)->actorType == ACTOR_BOAR) self->inAction = 0;
    } else {
        SendEvent_RideState2(&gEvents, EVENT_TO_ACTORS | 0x6C, 0, self, AvatarModeMount__GetMountEventHandler(self->mode));
    }
}

// Y button: leaves a rhino or a catapult.
void AvatarRideState__LeaveRhinoOrCatapult(RideState* self)
{
    if (self->mode->mount) {
        int leave = 0;
        if (!AvatarModeMount__IsMover(self->mode) || CAvatar__GetMount(self->mode)->actorType == ACTOR_RHINO) leave = 1;
        if (leave) AvatarRideState__JumpOff(self);
    }
}
}

// Every frame. Before the action the creature moves with the speed of this state. During it the state follows the
// creature, the avatar leans with the stick (15% of the way in a frame) and two animation channels of the avatar run at a
// sixth of the speed.
void AvatarRideState::Think()
{
    if (!mode->mount) return;
    if (!inAction) {
        if (AvatarModeMount__IsMover(mode)) CAvatar__GetMount(mode)->moveSpeed = speed;
        return;
    }
    if (AnimClass(avatar) == ANIM_RIDE_LEAN) {
        CActor__SetFrameFraction(mode->avatar, 0, lean);
        float now = lean;
        float target = targetLean;
        if (now != target) lean = (target - now) * 0.15f + now;
    }
    if (AvatarModeMount__IsMover(mode)) speed = CAvatar__GetMount(mode)->moveSpeed;
    if (AnimClass(avatar) == ANIM_RIDE_LEAN) {
        AnimPlayer__SetRate(&mode->avatar->ts->players[0], speed * (1.0f / 6.0f));
        AnimPlayer__SetRate(&mode->avatar->ts->players[1], speed * (1.0f / 6.0f));
    }
}

void AvatarRideState::Step(F32 dt) { AvatarMountState::Step(dt); }

// After the movement: a creature that is not in its action stops, except a boar.
void AvatarRideState::AfterSteps()
{
    if (mode->mount && !inAction) {
        speed = 0.0f;
        if (AvatarModeMount__IsMover(mode) && CAvatar__GetMount(mode)->actorType != ACTOR_BOAR)
            CSimple__SetRotVel(CAvatar__GetMount(mode), &kZeroVector);
    }
    AvatarRideState__UpdateHint(this);
}

#ifdef WHOLE_UNIT
// Not in retail: its linker dropped what nothing calls, but kept the constants. The code is a guess: the angle to an actor
// at the right distance and in front of the avatar, like CAvatar__FindCreatureToRide.
extern "C" float AvatarRideState__Dropped(CAvatar* avatar, CActor* actor)
{
    Vec3f d = actor->Pos() - avatar->Pos();
    if (Abs(Y(d)) > 0.08f) return kPI;
    float distSq = LenSqXZ(d);
    if (distSq > 2.4264002f || distSq < 0.44f * 0.44f) return kPI;
    if (Dot(d, avatar->vel) < 0.0f) return kPI;
    F32 angle;
    Camera__TryComputeHeadingBetweenXZPoints(&avatar->CActor::pos, X(actor->Pos()), Z(actor->Pos()), &angle);
    return WrapPi(angle * kDegToRad - avatar->yaw);
}
#endif

// Puts the avatar on the seat, turned and moving like the mount. In a catapult it leans against the steering.
void AvatarRideState::FollowSupport()
{
    if (AvatarModeMount__IsMover(mode)) {
        CAvatar__GetMount(mode)->GetSeatPosition(&avatar->pos);
        CAvatar__GetMount(mode)->GetSeatRotation(&avatar->rot);
        avatar->yaw = Y(CAvatar__GetMount(mode)->angles);
        avatar->vel = CAvatar__GetMount(mode)->vel;
        avatar->angVel = CAvatar__GetMount(mode)->angVel;
    } else if (AvatarModeMount__IsCatapult(mode)) {
        CCatapult* catapult = AvatarModeMount__GetCatapult(mode);
        CCatapult__GetSeatPosition(catapult, &avatar->pos);
        avatar->rot.Assign(catapult->rot);
        avatar->vel = catapult->vel;
        avatar->angVel = catapult->angVel;
        Vec3f forward;
        forward = avatar->rot.Fwd();
        avatar->yaw = YawN(forward);
        CActor__SetFrameFraction(avatar, 0, 1.0f - (catapult->steering * 0.5f + 0.5f));
    }
}

void AvatarRideState::HandleEvent(int id, void* data, CActor* sender)
{
    Vec3f vel;
    switch ((U32)id & 0xFFFF) {
    case 0x82:                              // back to plain riding
        speed = 0.0f;
        inAction = 0;
        CAvatar__StartAnimation(avatar, ANIM_RIDE, 1, 1, 0, 1);
        break;
    case EVENT_FALL_DEATH:
        if (mode->mount)
            SendEvent_RideState2(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_FALL_DEATH, 0, this, AvatarModeMount__GetMountEventHandler(mode));
        break;
    case 0x77:                              // thrown off with 30 units per second
        if (mode->mount) {
            CAvatar__StartAnimation(avatar, ANIM_THROWN_OFF, 1, 1, 0, 1);
            vel = mode->mount->rot.Fwd();
            vel.Normalize();
            vel = vel * 30.0f;
            SetY(vel, 3.5f);
            avatar->vel = vel;
            AddY(avatar->pos, 1.0f);
            S32 control;
            control = 0;
            avatar->control->Set(&control);
            AvatarRideState__Dismount(this);
        }
        break;
    case 0x2C:                              // thrown off with 7, sent by a catapult that ejects its driver
        if (mode->mount) {
            CAvatar__StartAnimation(avatar, ANIM_THROWN_OFF, 1, 1, 0, 1);
            vel = mode->mount->rot.Fwd();
            vel.Normalize();
            vel = vel * 7.0f;
            SetY(vel, 2.0f);
            avatar->vel = vel;
            AddY(avatar->pos, 0.5f);
            S32 control;
            control = 0;
            avatar->control->Set(&control);
            AvatarRideState__Dismount(this);
        }
        break;
    case EVENT_ACTOR_REMOVED:
        if (sender == mode->mount) AvatarModeMount__SetMount(mode, 0);
        break;
    }
}

extern "C" {
// Separates the avatar and its mount: the mount no longer rises, the camera of a catapult gets its old distances back,
// both forget each other.
void AvatarRideState__Dismount(RideState* self)
{
    SendEvent_RideState2(&gEvents, EVENT_TO_ACTORS | 0x13, 0, self, AvatarModeMount__GetMountEventHandler(self->mode));
    Vec3f vel;
    if (AvatarModeMount__IsMover(self->mode)) {
        vel = CAvatar__GetMount(self->mode)->vel;
        Vec3f& v = vel;
        if (v.y > 0.0f) {
            v.y = 0.0f;
            CAvatar__GetMount(self->mode)->vel = vel;
        }
    } else if (AvatarModeMount__IsCatapult(self->mode)) {
        CAvatar__SetFlags(self->avatar, 1);
        Mat33 inertia;
        Vec3f center;
        Mat33 orient;
        Vec3f bodyVel;
        Vec3f angVel;
        F32 mass;
        Body(AvatarModeMount__GetCatapult(self->mode)).GetState(&mass, &inertia, &center, &orient, &bodyVel, &angVel);
        if (bodyVel.y > 0.0f) {
            SetY(bodyVel, 0.0f);
            Body(AvatarModeMount__GetCatapult(self->mode)).SetVelocity(bodyVel, angVel);
        }
        RideCamera(gCameraMgr);             // the result is not used
        gCameraMgr[self->avatar->playerIndex].blending = 1;
        FollowCamera* camera = RideCamera(self->avatar->camera);
        FollowCamera__SetDistance(camera, 0, self->savedCamera[0], 3.39e38f);
        FollowCamera__SetHeight(camera, 0, self->savedCamera[1]);
        FollowCamera__SetFocalHeight(camera, 0, self->savedCamera[2]);
    }
    CMover* creature = 0;
    if (AvatarModeMount__IsMover(self->mode)) creature = CAvatar__GetMount(self->mode);
    SetNoCollide(self->avatar, creature);
    if (AvatarModeMount__IsMover(self->mode)) {
        CAvatar__GetMount(self->mode)->rider = 0;
    } else if (AvatarModeMount__IsCatapult(self->mode)) {
        AvatarModeMount__GetCatapult(self->mode)->rider = 0;
        CCatapult__SetDriver(AvatarModeMount__GetCatapult(self->mode), -1);
    }
    ClearCategory(self->mode->mount, kLayer00000002);
    int none = 0;
    AvatarModeMount__SetMount(self->mode, 0);
    CProtagonist__AttachTo(self->avatar, 0);
    self->avatar->ignoreActor = (CActor*)none;
}

// The stick. A boar has its own steering. In the lean animation x chooses the frame, 0.3 in the middle. The rhino turns to
// where the stick points, seen from the camera, and runs with 2 units per second at most.
void AvatarRideState__OnStick(RideState* self, float x, float y)
{
    CMover* creature = CAvatar__GetMount(self->mode);
    if (creature && creature->actorType == ACTOR_BOAR) AvatarRideState__SteerBoar(self, x, y);
    if (AnimClass(self->avatar) == ANIM_RIDE_LEAN) {
        self->targetLean = x * 0.5f + 0.5f;
        if (self->targetLean == 0.5f) self->targetLean = 0.3f;
    }
    if (creature && (creature->actorType == ACTOR_RHINO || creature->actorType == ACTOR_TYPE_15) && !self->inAction) {
        CCameraMgr* cameras = self->mode->avatar->camera;
        int cameraType = 0;
        if (!Avatar__AreInputAxesNearZero(x, y) && cameras) {
            cameraType = cameras->stack.CurrentId();
        } else if (creature && creature->actorType == ACTOR_BOAR) {
            self->speed = 0.0f;
            CMover__MoveForward(creature, 0.0f);
        }
        float dead = 0.3f;
        float amount = Avatar__GetInputLength(x, y);
        if (cameraType == kFollowCam && AnimClass(self->avatar) == ANIM_RIDE) {
            float heading = FollowCamera__GetHeadingRadians((FollowCamera*)(Camera*)cameras->stack.cur);
            heading = WrapPi(heading + Avatar__GetInputAngleRadians(x, y));
            self->turn = WrapPi(heading - Y(creature->angles));
            if (creature && creature->actorType == ACTOR_BOAR) {
                self->speed = (amount - dead) * 5.0f / (1.0f - dead);
                if (self->speed == 0.0f) CMover__MoveForward(creature, 0.0f);
            } else {
                self->speed = (amount - dead) * 2.0f / (1.0f - dead);
            }
            AvatarRideState__AvoidObstacles(self);
            CSimple__RotateToYAngleRelative(creature, self->turn, 1.0f, 0.0f);
            if (self->speed >= 0.0f) CMover__MoveForward(creature, self->speed);
            else self->speed = 0.0f;
        }
        if (self->speed > 0.01f) AnimPlayer__SetRate(&self->mode->avatar->ts->players[0], self->speed * 0.6f);
    }
}

// Steers a boar: x turns it with 90 degrees per second. If it is turned on the spot by more than 45 degrees away from the
// view, the camera swings behind it. Pulling back shortens the times that its script takes to slow down and to stop.
void AvatarRideState__SteerBoar(RideState* self, float x, float y)
{
    CMover* boar = CAvatar__GetMount(self->mode);
    if (AnimClass(boar) == ANIM_CREATURE_BUSY) return;
    self->turn = -x * ToRad(90.0f) * gTime.dt;
    CSimple__RotateToYAngle(boar, Y(boar->angles) + self->turn, 0.0f, 0.0f);
    self->speed = CAvatar__GetMount(self->mode)->moveSpeed;
    if (self->speed != 0.0f || Abs(x) < 1e-7f) self->cameraSwinging = 0;
    if (self->speed == 0.0f && gCameraMgr->stack.CurrentId() == kFollowCam) {
        CCameraMgr* cameras = self->avatar->camera;
        float viewYaw = Atan2(-cameras->rot.m[6], -cameras->rot.m[8]);
        float away = WrapPi(Y(boar->angles) - viewYaw);
        if (self->cameraSwinging || Abs(away) > ToRad(45.0f)) {
            FollowCamera__SetFlags(RideCamera(gCameraMgr), kFollowSwingBehind);
            self->cameraSwinging = 1;
        }
    }
    if (y < -0.5) {
        float time = ScriptGetVariableFloat(boar->ts, TS_THREAD_AI, "fRidingStopTime");
        ts_SetVarFloat(boar->ts, TS_THREAD_AI, "fRidingStopTime", time - gTime.dt * 2.0f);
        time = ScriptGetVariableFloat(boar->ts, TS_THREAD_AI, "fRidingSlowDownTime");
        ts_SetVarFloat(boar->ts, TS_THREAD_AI, "fRidingSlowDownTime", time - gTime.dt * 2.0f);
    }
}

// Two handlers that do nothing and are bound to no input.
void AvatarRideState__UnusedHandlerA(RideState* self) {}
void AvatarRideState__UnusedHandlerB(RideState* self) {}

// Keeps the creature away from walls and edges. An obstacle in front stops it, a turn towards one at the side becomes a slow
// turn away. If there is no ground below one corner it turns away from that side, faster and pushed 0.15 aside if there is
// no ground near its nose either. A vertical segment is prepared for this last test but never given to the query, which casts
// its default ray.
void AvatarRideState__AvoidObstacles(RideState* self)
{
    int blocked = 0;                        // not used
    if (!AvatarModeMount__IsMover(self->mode)) return;
    Vec3f push, nose, offset;
    Segment down;
    RayHit hit;
    CQueryLine query;
    query.GetRay().SetMode(kRayNearest);
    query.Ignore(self->mode->mount);
    query.excludeMask = kLayer02000000;
    int found = CMover__AvoidPit(CAvatar__GetMount(self->mode), kLayer02000000.Plus(kLayer00000008), 0.7f, 1.3f);
    if ((found & PROBE_FRONT) == PROBE_FRONT) {
        self->speed = 0.0f;
        blocked = 1;
    } else if (found & PROBE_NO_GROUND_A) {
        ZeroVec(offset);
        SetZ(offset, 0.1f);
        offset = offset * CAvatar__GetMount(self->mode)->rot;
        nose = Pos(CAvatar__GetMount(self->mode)) + offset;
        down.a = nose;
        down.b = nose;
        down.a.y = nose.y + 1.0f;
        down.b.y = nose.y - 1.0f;
        if (hit.Fill(query.GetRay(), gCollision->Find(&query)) && nose.y - hit.pos.y < 0.25f) {
            self->turn = -0.2f;
        } else {
            self->turn = -0.4f;
            ZeroVec(push);
            push.x = -0.15f;
            push = push * CAvatar__GetMount(self->mode)->rot;
            Pos(CAvatar__GetMount(self->mode)) = Pos(CAvatar__GetMount(self->mode)) + push;
        }
    } else if (found & PROBE_NO_GROUND_B) {
        ZeroVec(offset);
        SetZ(offset, 0.1f);
        offset = offset * CAvatar__GetMount(self->mode)->rot;
        nose = Pos(CAvatar__GetMount(self->mode)) + offset;
        down.a = nose;
        down.b = nose;
        down.a.y = nose.y + 1.0f;
        down.b.y = nose.y - 1.0f;
        if (hit.Fill(query.GetRay(), gCollision->Find(&query)) && nose.y - hit.pos.y < 0.25f) {
            self->turn = 0.2f;
        } else {
            self->turn = 0.4f;
            ZeroVec(push);
            push.x = 0.15f;
            push = push * CAvatar__GetMount(self->mode)->rot;
            Pos(CAvatar__GetMount(self->mode)) = Pos(CAvatar__GetMount(self->mode)) + push;
        }
    } else if (found & PROBE_PLUS_30) {
        if (self->turn > 0.0f) self->turn = -0.2f;
    } else if (found & PROBE_PLUS_60) {
        if (self->turn > 0.0f) self->turn = -0.2f;
    } else if (found & PROBE_MINUS_30) {
        if (self->turn < 0.0f) self->turn = 0.2f;
    } else if (found & PROBE_MINUS_60) {
        if (self->turn < 0.0f) self->turn = 0.2f;
    }
}

// Looks for a creature to get on: not further than 1.15 away and 0.25 above or below, and less than 45 degrees to the
// side. Writes its position to `out` and returns 1 if there is one.
int CAvatar__FindCreatureToRide(CAvatar* avatar, Vec3f* out)
{
    int count = avatar->nearby.Count();
    for (int i = 0; i < count; i++) {
        CMover* creature = (CMover*)avatar->nearby[i];
        if (creature && IsType(creature, kClass_Mover) &&
            (creature->actorType == ACTOR_RHINO || creature->actorType == ACTOR_TYPE_15 || creature->actorType == ACTOR_BOAR ||
             creature->actorType == ACTOR_PHOENIX)) {
            Vec3f d;
            Vec3f from(avatar->Pos());
            Vec3f to = creature->CActor::pos;
            float yaw = WrapPi(avatar->yaw);
            WrapPi(Y(creature->angles));    // the result is not used
            d = from - to;
            if (Abs(Y(d)) < 0.25f && LenSqXZ(d) < 1.15f * 1.15f) {
                F32 angle;
                Camera__TryComputeHeadingBetweenXZPoints(&from, to.x, to.z, &angle);
                angle = WrapPi(angle * kDegToRad - yaw) * kRadToDeg;
                if (Abs(angle) < 45.0f) {
                    if (creature->actorType == ACTOR_RHINO) HintTable__Show(&gGame->hints, HINT_MOUNT_RHINO, 0.0f, 0);
                    *out = creature->CActor::pos;
                    return 1;
                }
            }
        }
    }
    return 0;
}

// Shows a hint in a catapult that can be left, and none otherwise.
void AvatarRideState__UpdateHint(RideState* self)
{
    int hint = HINT_NONE;
    float time = 0.0f;
    if (AvatarModeMount__IsCatapult(self->mode)) {
        CAvatar* avatar = self->avatar;
        if (avatar->canLeaveCatapult && avatar->leaveCatapultHint) hint = HINT_LEAVE_CATAPULT;
    }
    HintTable__Show(&gGame->hints, hint, time, 0);
}
}
