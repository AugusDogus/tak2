// The state in which the avatar rides the throne CNutcracker down its path.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/floater.h"
#include "game/offset.h"
#include "math/geom.h"
#include "game/inline/avatar_helpers.h"

extern "C" {
CMover* GetMountedMover(AvatarModeMount* mode) asm("CAvatar__GetMount");
FollowCamera* FindFollowCamera(CameraStack* stack, int type) asm("CameraStack__Find");
UserCamera* FindUserCamera(CameraStack* stack, int type) asm("CameraStack__Find");
}

enum { kEventReset = EVENT_TO_AVATARS | 0x2C };

// Animations of the avatar.
enum {
    ANIM_JUMP_ThroneState = 0x300,
    ANIM_THROWN_OFF_ThroneState = 0x2D00,
    ANIM_RIDE_THRONE = 0x2E00
};

// A row and a column of AvatarInputMap::handlers.

#ifndef WHOLE_UNIT
extern template struct FunctorA<AvatarThroneState>;
extern template struct LazyValue<AvatarThroneState, S32>;
#endif

static inline CNutcracker* Throne(AvatarThroneState* self) { return (CNutcracker*)(CActor*)self->mode->mount; }

AvatarThroneState::AvatarThroneState(CAvatar* avatar, AvatarModeMount* mode)
    : AvatarMountState(avatar, mode), on_114(this, &AvatarThroneState::On_8017AFB4)
{
}

// The B button lets the avatar get off.
void AvatarThroneState::Init()
{
    unk_F4 = 1;
    unk_F8.Init(this, &AvatarThroneState::ComputeUnkF8);
    avatar->unk_400 = &unk_F8;
    avatar->unk_400->Set(&unk_F4);
    inputs.handlers[INPUT_B][INPUT_PRESSED] = &on_114;
}

// Every frame: the stick of the rider sets the two layers of the animation, and the avatar takes over the place and the
// movement of the throne. The heading is the direction of travel, or that of the throne when it stands.
void AvatarThroneState::FollowSupport()
{
    if (mode->mount) {
        CActor__SetFrameFraction(avatar, 0, Throne(this)->steering);
        CActor__SetFrameFraction1(avatar, Throne(this)->lean);
        GetMountedMover(mode)->GetSeatPosition(&avatar->pos);
        GetMountedMover(mode)->GetSeatRotation(&avatar->rot);
        avatar->vel = Throne(this)->unk_63C;
        avatar->angVel = Throne(this)->angVel;
        Vec3f dir = Throne(this)->moveVelocity;
        if (dir.x != 0.0f || Z(dir) != 0.0f) {
            dir = Unit(dir);
            avatar->yaw = Yaw(dir);
        } else {
            avatar->yaw = Rad(Throne(this)->startHeading);
        }
    }
}

void AvatarThroneState::Begin()
{
    CAvatar__SetInputMap(avatar, &inputs);
    CAvatar__StartAnimation(avatar, ANIM_RIDE_THRONE, 1, 1, 0, 1);
    CProtagonist__AttachTo(avatar, (CProtagonist*)mode->mount);
    CNutcracker* throne = Throne(this);
    CNutcracker__StartRide(throne, (ControllerMap*)(char*)CAvatar__GetControllerMap(avatar));
    GetMountedMover(mode)->rider = (CMover*)(CActor*)avatar;
    CameraStack* cameras = &avatar->camera->stack;
    savedCameraDistance = FindFollowCamera(cameras, kFollowCam)->defaultDistance;
    UserCamera* camera = FindUserCamera(cameras, kUserCam);
    fn_80103440(camera);
    camera->player = avatar;
    UserCamera__Start(camera, kUserCamChaseFar);
}

void AvatarThroneState::End()
{
    CameraStack* cameras = &avatar->camera->stack;
    UserCamera* camera = FindUserCamera(cameras, kUserCam);
    camera->player = avatar;
    UserCamera__End(camera);
    FollowCamera__Reset(FindFollowCamera(cameras, kFollowCam));
}

// As FollowSupport, without the animation. The ride ends when the throne goes back to its start.
void AvatarThroneState::Step(F32 dt)
{
    if (mode->mount) {
        GetMountedMover(mode)->GetSeatPosition(&avatar->pos);
        GetMountedMover(mode)->GetSeatRotation(&avatar->rot);
        avatar->vel = Throne(this)->moveVelocity;
        avatar->angVel = Throne(this)->angVel;
        Vec3f dir = Throne(this)->moveVelocity;
        if (dir.x != 0.0f || Z(dir) != 0.0f) {
            dir = Unit(dir);
            avatar->yaw = Yaw(dir);
        } else {
            avatar->yaw = Rad(Throne(this)->startHeading);
        }
        if (Throne(this)->resetting) AvatarThroneState__GetOff(this);
    }
    AvatarModeMount__Step(mode, dt);
}

// Gets off, also with the B button. If unk_690 is set the throne throws the avatar off to the side, 7 units per second and against
// the direction of travel; otherwise the avatar keeps the velocity of the throne.
extern "C" void AvatarThroneState__GetOff(AvatarThroneState* self)
{
    if (Throne(self)->unk_690) CAvatar__StartAnimation(self->avatar, 0x2D00, 1, 1, 0, 1);
    else CAvatar__StartAnimation(self->avatar, 0x300, 1, 1, 0, 1);
    CNutcracker__EndRide(Throne(self));
    if (Throne(self)->unk_690) {
        Vec3f side;
        side = self->avatar->rot.Right();
        float along = Dot(side, Unit(Throne(self)->vel));
        if (along < 0.0f) side *= -1.0f;
        SetY(side, 0.0f);
        side *= 7.0f;
        self->avatar->vel = Throne(self)->vel * -0.7f + side;
        AddY(self->avatar->vel, 2.0f);
        AddY(self->avatar->pos, 0.5f);
    } else {
        self->avatar->vel = Throne(self)->vel;
        AddY(self->avatar->vel, 2.0f);
        AddY(self->avatar->pos, 0.5f);
    }
    AvatarModeMount__SetMount(self->mode, 0);
    CProtagonist__AttachTo(self->avatar, 0);
}

// What the avatar does not collide with: its throne.
ActorInterface* AvatarThroneState::GetIgnoredInterface() { return GetMountedMover(mode); }

// The method of unk_F8: the value stays as it was set.
extern "C" void AvatarThroneState__ComputeUnkF8(AvatarThroneState* self) { self->unk_F8.valid = 1; }

void AvatarThroneState::HandleEvent(int id, void* data, CActor* sender)
{
    if (id == kEventReset && mode->mount) {
        LazyValueBase* control = avatar->control;
        S32 on = 0;
        control->Set(&on);
        AvatarThroneState__GetOff(this);
    }
}
