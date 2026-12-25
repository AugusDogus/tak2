// The mount state of an avatar in a power cannon (CPowerCannon).
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/events.h"
#include "game/level.h"
#include "game/world.h"
#include "math/geom.h"

enum {
    ANIM_GET_OUT = 0x300,
    ANIM_ENTER_CANNON = 0x6E00,
    HINT_CANNON = 62,
    USER_CAM_CANNON = 3                 // argument of UserCamera__Start
};

static inline CPowerCannon* GetCannon(AvatarModeMount* mode) { return (CPowerCannon*)AvatarModeMount__GetMover(mode); }

AvatarCannonState::AvatarCannonState(CAvatar* avatar, AvatarModeMount* mode)
    : AvatarMountState(avatar, mode), onGetOut(this, &AvatarCannonState::GetOut)
{
}

void AvatarCannonState::Init() {}

// The avatar takes its seat. It would face where the cannon moves, but moveVelocity is always 0. Then the heading of the cannon counts,
// which is in radians and is converted from degrees here all the same.
void AvatarCannonState::FollowSupport()
{
    if (GetCannon(mode)) {
        GetCannon(mode)->GetSeatPosition(&avatar->CActor::pos);
        GetCannon(mode)->GetSeatRotation(&avatar->rot);
        CAvatar* a = avatar;
        a->vel = GetCannon(mode)->gunnerVelocity;
        CAvatar* b = avatar;
        b->angVel = GetCannon(mode)->angVel;
        Vec3f move = GetCannon(mode)->moveVelocity;
        if (move.x != 0.0f || Z(move) != 0.0f) {
            move = Unit(move);
            avatar->yaw = Yaw(move);
        } else {
            avatar->yaw = Rad(GetCannon(mode)->lastHeading);
        }
    }
}

static inline void SetHandler_CannonState(AvatarInputMap* map, int input, Functor* pressed) { map->handlers[input][AVATAR_INPUT_PRESSED] = pressed; }
// The two do not collide with each other; the avatar hears when the cannon is removed.
static inline void IgnoreMount(CActor* actor, CActor* mount)
{
    actor->ignoreActor = mount;
    if (mount) mount->deathEvents |= EVENT_TO_AVATARS;
}
static inline void IgnoreInterface(CSimple* self, ActorInterface* other)
{
    self->ignoreInterface = other;
    if (other) {
        self->ignoreActor = other->GetActor();
        self->ignoredActor = self->ignoreInterface->GetActor();
        if (gIgnoredActorEvents) self->ignoredActor->deathEvents |= gIgnoredActorEvents;
    } else {
        self->ignoreActor = 0;
        self->ignoredActor = 0;
    }
}

// Gets in. The button that lets the avatar out does not work in Chuckin' Chickens.
void AvatarCannonState::Begin()
{
    AvatarInputMap* map = &inputs;
    CAvatar__SetInputMap(avatar, map);
    if (gWorld->setup->level != LEVEL_D_SKEE) SetHandler_CannonState(map, AVATAR_INPUT_X, &onGetOut);
    CAvatar__StartAnimation(avatar, ANIM_ENTER_CANNON, 1, 0, 0, 1);
    CProtagonist__AttachTo(avatar, GetCannon(mode));
    CPowerCannon__Enter(GetCannon(mode), (ControllerMap*)CAvatar__GetControllerMap(avatar));
    GetCannon(mode)->gunner = avatar;
    GetCannon(mode)->rider = (CMover*)(CActor*)(CAvatar*)avatar;
    CameraStack* cameras = &avatar->camera->stack;
    savedCameraDistance = ((FollowCamera*)CameraStack__Find(cameras, kFollowCam))->defaultDistance;
    UserCamera* camera = (UserCamera*)CameraStack__Find(cameras, kUserCam);
    camera->player = avatar;
    UserCamera__Start(camera, USER_CAM_CANNON);
    IgnoreMount(avatar, GetCannon(mode));
    IgnoreInterface(GetCannon(mode), avatar->collision);
    if (!(gLevels[gWorld->setup->level].flags & LEVEL_DINKY_GAME)) HintTable__Show(&gGame->hints, HINT_CANNON, 5.0f, 1);
}

void AvatarCannonState::End()
{
    if (avatar->healthState > 2) GetOut();
    avatar->ignoreActor = 0;
    if (GetCannon(mode)) {
        CPowerCannon* cannon = GetCannon(mode);
        cannon->ignoreInterface = 0;
        cannon->ignoreActor = 0;
        cannon->ignoredActor = 0;
    }
    CameraStack* cameras = &avatar->camera->stack;
    UserCamera* camera = (UserCamera*)CameraStack__Find(cameras, kUserCam);
    camera->player = avatar;
    UserCamera__End(camera);
    FollowCamera__Reset((FollowCamera*)CameraStack__Find(cameras, kFollowCam));
    HintTable__Clear(&gGame->hints);
}

// Keeps the avatar on its seat until the cannon is reset or the avatar is dead.
void AvatarCannonState::Step(F32 dt)
{
    if (GetCannon(mode)) {
        GetCannon(mode)->GetSeatPosition(&avatar->CActor::pos);
        GetCannon(mode)->GetSeatRotation(&avatar->rot);
        CAvatar* a = avatar;
        a->vel = GetCannon(mode)->moveVelocity;
        a = avatar;
        a->angVel = GetCannon(mode)->angVel;
        Vec3f move = GetCannon(mode)->moveVelocity;
        if (move.x != 0.0f || Z(move) != 0.0f) {
            move = Unit(move);
            avatar->yaw = Yaw(move);
        } else {
            avatar->yaw = Rad(GetCannon(mode)->lastHeading);
        }
        if (GetCannon(mode)->resetting || avatar->health == 0.0f) GetOut();
    }
    AvatarModeMount__Step(mode, dt);
}

// Gets out: 0.75 up and 1.75 behind the cannon. Here the heading is taken as radians, which it is.
void AvatarCannonState::GetOut()
{
    CAvatar__StartAnimation(avatar, ANIM_GET_OUT, 1, 1, 0, 1);
    CPowerCannon__Leave(GetCannon(mode));
    Vec3f vel = GetCannon(mode)->vel;
    Vec3f n = vel;
    avatar->vel = n;
    n.Normalize();
    AddY(avatar->vel, 0.5f);
    AddY(avatar->CActor::pos, 0.75f);
    Vec3f back;
    back = GetCannon(mode)->rot.Fwd();
    SetY(back, 0.0f);
    back *= -1.75f;
    avatar->CActor::pos += back;
    avatar->vel += back;
    avatar->yaw = GetCannon(mode)->lastHeading;
    avatar->OnMoved();
    avatar->UpdateInstanceMatrix();
    if (Y(vel) > 0.0f) {
        SetY(vel, 0.0f);
        GetCannon(mode)->vel = vel;
    }
    if (GetCannon(mode)) {
        CPowerCannon* cannon = GetCannon(mode);
        cannon->ignoreInterface = 0;
        cannon->ignoreActor = 0;
        cannon->ignoredActor = 0;
    }
    AvatarModeMount__SetMount(mode, 0);
    CProtagonist__AttachTo(avatar, 0);
}

ActorInterface* AvatarCannonState::GetIgnoredInterface() { return GetCannon(mode); }

// EVENT_DISMOUNT, which also resets the cannon, throws the avatar out and takes the control away.
void AvatarCannonState::HandleEvent(int id, void* data, CActor* sender)
{
    if (id == (EVENT_TO_AVATARS | EVENT_DISMOUNT) && GetCannon(mode)) {
        LazyValueBase* control = avatar->control;
        S32 none = 0;
        control->Set(&none);
        GetOut();
    }
}
