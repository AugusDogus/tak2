// The state in which the avatar rides the throne CNutcracker down its path.
#define OWNS_801795D8
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/floater.h"
#include "game/offset.h"
#include "math/geom.h"

extern "C" {
CMover* GetMountedMover(AvatarModeMount* mode) asm("CAvatar_GetMount");
FollowCamera* FindFollowCamera(CameraStack* stack, int type) asm("CameraList_Find");
UserCamera* FindUserCamera(CameraStack* stack, int type) asm("CameraList_Find");
void fn_8017AFB4(AvatarMountState_36B560* self);
}

enum { kEventReset = 0x1002C };

extern template struct FunctorA<AvatarMountState_36B560>;
extern template struct LazyValue<AvatarMountState_36B560, S32>;

// Gives a name to the method of unk_F8, which the class does not declare.
struct ThroneValue : AvatarMountState_36B560 {
    ThroneValue();
    void Compute() asm("fn_8017B384");
};

static inline CNutcracker* Throne(AvatarMountState_36B560* self) { return (CNutcracker*)(CActor*)self->mode->mount; }

AvatarMountState_36B560::AvatarMountState_36B560(CAvatar* avatar, AvatarModeMount* mode)
    : AvatarMountState(avatar, mode), on_114(this, &AvatarMountState_36B560::On_8017AFB4)
{
}

// Input 0 lets the avatar get off.
void AvatarMountState_36B560::Init()
{
    OFF(S32, this, 0xF4) = 1;
    unk_F8.Init(this, (LazyValue<AvatarMountState_36B560, S32>::Method)&ThroneValue::Compute);
    avatar->unk_400 = &unk_F8;
    avatar->unk_400->Set(&unk_F4);
    inputs.handlers[0][0] = &on_114;
}

// Every frame: the stick of the rider sets the two layers of the animation, and the avatar takes over the place and the
// movement of the throne. The heading is the direction of travel, or that of the throne when it stands.
void AvatarMountState_36B560::AvatarState_v13()
{
    if (mode->mount) {
        fn_8023BDC4(avatar, 0, Throne(this)->steering);
        fn_8023BDF4((char*)avatar, Throne(this)->lean);
        GetMountedMover(mode)->Mover_v59(&avatar->pos);
        GetMountedMover(mode)->Mover_v60(&avatar->rot);
        avatar->vel = OFF(Vec3f, Throne(this), 0x63C);
        avatar->angVel = Throne(this)->angVel;
        Vec3f dir = Throne(this)->unk_630;
        if (dir.x != 0.0f || Z(dir) != 0.0f) {
            dir = Unit(dir);
            avatar->yaw = Yaw(dir);
        } else {
            avatar->yaw = Rad(Throne(this)->startHeading);
        }
    }
}

void AvatarMountState_36B560::Begin()
{
    fn_8010F194(avatar, &inputs);
    CAvatar_StartAnimation(avatar, 0x2E00, 1, 1, 0, 1);
    fn_80250BD4(avatar, mode->mount);
    CNutcracker* throne = Throne(this);
    fn_800F3780((char*)throne, fn_8010F250((char*)avatar));
    GetMountedMover(mode)->rider = (CMover*)(CActor*)avatar;
    CameraStack* cameras = &avatar->camera->stack;
    unk_110 = FindFollowCamera(cameras, kFollowCam)->defaultDistance;
    UserCamera* camera = FindUserCamera(cameras, kUserCam);
    fn_80103440((char*)camera);
    camera->player = avatar;
    fn_80103000(camera, kUserCamChaseFar);
}

void AvatarMountState_36B560::End()
{
    CameraStack* cameras = &avatar->camera->stack;
    UserCamera* camera = FindUserCamera(cameras, kUserCam);
    camera->player = avatar;
    fn_8010329C(camera);
    fn_800FC350(FindFollowCamera(cameras, kFollowCam));
}

// As AvatarState_v13, without the animation. The ride ends when the throne goes back to its start.
void AvatarMountState_36B560::Step(F32 dt)
{
    if (mode->mount) {
        GetMountedMover(mode)->Mover_v59(&avatar->pos);
        GetMountedMover(mode)->Mover_v60(&avatar->rot);
        avatar->vel = Throne(this)->unk_630;
        avatar->angVel = Throne(this)->angVel;
        Vec3f dir = Throne(this)->unk_630;
        if (dir.x != 0.0f || Z(dir) != 0.0f) {
            dir = Unit(dir);
            avatar->yaw = Yaw(dir);
        } else {
            avatar->yaw = Rad(Throne(this)->startHeading);
        }
        if (Throne(this)->resetting) fn_8017AFB4(this);
    }
    fn_8012A154(mode, dt);
}

// Gets off, also on input 0. If unk_690 is set the throne throws the avatar off to the side, 7 units per second and against
// the direction of travel; otherwise the avatar keeps the velocity of the throne.
extern "C" void fn_8017AFB4(AvatarMountState_36B560* self)
{
    if (Throne(self)->unk_690) CAvatar_StartAnimation(self->avatar, 0x2D00, 1, 1, 0, 1);
    else CAvatar_StartAnimation(self->avatar, 0x300, 1, 1, 0, 1);
    fn_800F38C0((char*)Throne(self));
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
    fn_8012A15C(self->mode, 0);
    fn_80250BD4(self->avatar, 0);
}

// What the avatar does not collide with: its throne.
ActorInterface* AvatarMountState_36B560::AvatarState_v19() { return GetMountedMover(mode); }

// The method of unk_F8: the value stays as it was set.
extern "C" void fn_8017B384(AvatarMountState_36B560* self) { self->unk_F8.valid = 1; }

void AvatarMountState_36B560::HandleEvent(int id, void* data, CActor* sender)
{
    if (id == kEventReset && mode->mount) {
        LazyValueBase* control = avatar->control;
        S32 on = 0;
        control->Set(&on);
        fn_8017AFB4(this);
    }
}
