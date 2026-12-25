// The mount state of an avatar in a power cannon (CPowerCannon).
#define OWNS_80154C30
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/events.h"
#include "game/level.h"
#include "game/offset.h"
#include "game/world.h"
#include "math/geom.h"

enum {
    kInputLeave = 5,                    // AvatarInputMap::handlers
    kAnimLeave = 0x300,
    kAnimEnter = 0x6E00,
    kHintCannon = 62,
    kUserCamCannon = 3                  // argument of UserCamera__Start
};

extern template struct LazyValue<AvatarMountState_36BA40, S32>;
extern template struct FunctorA<AvatarMountState_36BA40>;

extern "C" {
extern U32 lbl_80405708;                // event groups that hear of the removal of an ignored actor
CPowerCannon* GetCannon(AvatarModeMount* mode) asm("CAvatar__GetMount");

void AvatarMountState_36BA40__GetOut(AvatarMountState_36BA40* self);
}

AvatarMountState_36BA40::AvatarMountState_36BA40(CAvatar* avatar, AvatarModeMount* mode)
    : AvatarMountState(avatar, mode), on_114(this, &AvatarMountState_36BA40::On_80155DCC)
{
}

void AvatarMountState_36BA40::Init() {}

// The avatar takes its seat. It faces where the cannon moves, or along the cannon when that stands still.
void AvatarMountState_36BA40::AvatarState_v13()
{
    if (GetCannon(mode)) {
        GetCannon(mode)->Mover_v59(&avatar->CActor::pos);
        GetCannon(mode)->Mover_v60(&avatar->rot);
        CAvatar* a = avatar;
        a->vel = OFF(Vec3f, GetCannon(mode), 0x83C);
        CAvatar* b = avatar;
        b->angVel = GetCannon(mode)->angVel;
        Vec3f move = GetCannon(mode)->unk_830;
        if (move.x != 0.0f || Z(move) != 0.0f) {
            move = Unit(move);
            avatar->yaw = Yaw(move);
        } else {
            avatar->yaw = Rad(GetCannon(mode)->lastHeading);
        }
    }
}

static inline void SetHandler(AvatarInputMap* map, int input, Functor* pressed) { map->handlers[input][0] = pressed; }
// The two do not collide with each other; the avatar hears when the cannon is removed.
static inline void SetMount(CActor* actor, CActor* mount)
{
    actor->ignoreActor = mount;
    if (mount) mount->deathEvents |= EVENT_TO_AVATARS;
}
static inline void IgnoreInterface(CSimple* self, ActorInterface* other)
{
    self->ignoreInterface = other;
    if (other) {
        self->ignoreActor = other->ActorInterface_v05();
        self->ignoredActor = self->ignoreInterface->ActorInterface_v05();
        if (lbl_80405708) self->ignoredActor->deathEvents |= lbl_80405708;
    } else {
        self->ignoreActor = 0;
        self->ignoredActor = 0;
    }
}

// Gets in. The button that lets the avatar out does not work in Chuckin' Chickens.
void AvatarMountState_36BA40::Begin()
{
    AvatarInputMap* map = &inputs;
    CAvatar__SetInputMap(avatar, map);
    if (gWorld->setup->level != LEVEL_D_SKEE) SetHandler(map, kInputLeave, &on_114);
    CAvatar__StartAnimation(avatar, kAnimEnter, 1, 0, 0, 1);
    CProtagonist__AttachTo(avatar, GetCannon(mode));
    CPowerCannon__Enter((char*)GetCannon(mode), (int)CAvatar__GetControllerMap((char*)(CAvatar*)avatar));
    GetCannon(mode)->gunner = avatar;
    GetCannon(mode)->rider = (CMover*)(CActor*)(CAvatar*)avatar;
    CameraStack* cameras = &avatar->camera->stack;
    unk_110 = ((FollowCamera*)CameraList__Find(cameras, kFollowCam))->defaultDistance;
    UserCamera* camera = (UserCamera*)CameraList__Find(cameras, kUserCam);
    camera->player = avatar;
    UserCamera__Start(camera, kUserCamCannon);
    SetMount(avatar, GetCannon(mode));
    IgnoreInterface(GetCannon(mode), (ActorInterface*)(CollisionInterface*)avatar->collision);
    if (!(gLevels[gWorld->setup->level].flags & LEVEL_DINKY_GAME)) CGameMgr__ShowHint((char*)&gGame->hints, kHintCannon, 5.0f, 1);
}

void AvatarMountState_36BA40::End()
{
    if (avatar->healthState > 2) AvatarMountState_36BA40__GetOut(this);
    avatar->ignoreActor = 0;
    if (GetCannon(mode)) {
        CPowerCannon* cannon = GetCannon(mode);
        cannon->ignoreInterface = 0;
        cannon->ignoreActor = 0;
        cannon->ignoredActor = 0;
    }
    CameraStack* cameras = &avatar->camera->stack;
    UserCamera* camera = (UserCamera*)CameraList__Find(cameras, kUserCam);
    camera->player = avatar;
    UserCamera__End(camera);
    FollowCamera__Reset((FollowCamera*)CameraList__Find(cameras, kFollowCam));
    HintTable__Clear((char*)&gGame->hints);
}

// Keeps the avatar on its seat until the cannon is reset or the avatar is dead.
void AvatarMountState_36BA40::Step(F32 dt)
{
    if (GetCannon(mode)) {
        GetCannon(mode)->Mover_v59(&avatar->CActor::pos);
        GetCannon(mode)->Mover_v60(&avatar->rot);
        CAvatar* a = avatar;
        a->vel = GetCannon(mode)->unk_830;
        a = avatar;
        a->angVel = GetCannon(mode)->angVel;
        Vec3f move = GetCannon(mode)->unk_830;
        if (move.x != 0.0f || Z(move) != 0.0f) {
            move = Unit(move);
            avatar->yaw = Yaw(move);
        } else {
            avatar->yaw = Rad(GetCannon(mode)->lastHeading);
        }
        if (GetCannon(mode)->resetting || avatar->health == 0.0f) AvatarMountState_36BA40__GetOut(this);
    }
    AvatarModeMount__Step(mode, dt);
}

// Gets out: 0.75 up and 1.75 behind the cannon.
extern "C" void AvatarMountState_36BA40__GetOut(AvatarMountState_36BA40* self)
{
    CAvatar__StartAnimation(self->avatar, kAnimLeave, 1, 1, 0, 1);
    CPowerCannon__Leave((char*)GetCannon(self->mode));
    Vec3f vel = GetCannon(self->mode)->vel;
    Vec3f n = vel;
    self->avatar->vel = n;
    n.Normalize();
    AddY(self->avatar->vel, 0.5f);
    AddY(self->avatar->CActor::pos, 0.75f);
    Vec3f back;
    back = GetCannon(self->mode)->rot.Fwd();
    SetY(back, 0.0f);
    back *= -1.75f;
    self->avatar->CActor::pos += back;
    self->avatar->vel += back;
    self->avatar->yaw = GetCannon(self->mode)->lastHeading;
    self->avatar->Actor_v17();
    self->avatar->Actor_v20();
    if (Y(vel) > 0.0f) {
        SetY(vel, 0.0f);
        GetCannon(self->mode)->vel = vel;
    }
    if (GetCannon(self->mode)) {
        CPowerCannon* cannon = GetCannon(self->mode);
        cannon->ignoreInterface = 0;
        cannon->ignoreActor = 0;
        cannon->ignoredActor = 0;
    }
    AvatarModeMount__SetMount(self->mode, 0);
    CProtagonist__AttachTo(self->avatar, 0);
}

ActorInterface* AvatarMountState_36BA40::AvatarState_v19() { return GetCannon(mode); }

// Event 0x2C, which also resets the cannon, throws the avatar out and takes the control away.
void AvatarMountState_36BA40::HandleEvent(int id, void* data, CActor* sender)
{
    if (id == (EVENT_TO_AVATARS | 0x2C) && GetCannon(mode)) {
        LazyValueBase* control = avatar->control;
        S32 none = 0;
        control->Set(&none);
        AvatarMountState_36BA40__GetOut(this);
    }
}
