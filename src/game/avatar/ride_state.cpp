// The state in which the avatar rides on a creature or in a catapult: setup and mounting.
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/level.h"
#include "game/simple.h"
#include "game/world.h"

// Animations of the avatar.
enum {
    ANIM_MOUNT = 0x3200,
    ANIM_ENTER_CATAPULT = 0x6800
};

enum { ITEM_THWARK = 5 };               // index in AvatarInventory::slots
enum { HINT_BOAR = 52 };
enum { kFollowSwingBehind = 0x5000000 };    // FollowCamera::flags while the avatar rides

extern "C" {
FollowCamera* FindFollowCamera(CameraStack* stack, int type) asm("CameraList__Find");
}

extern template struct FunctorA<AvatarMountState_36BC58>;
extern template struct FunctorB<AvatarMountState_36BC58>;

AvatarMountState_36BC58::AvatarMountState_36BC58(CAvatar* avatar, AvatarModeMount* mode)
    : AvatarMountState(avatar, mode),
      on_F4(this, &AvatarMountState_36BC58::On_801209FC),
      on_104(this, &AvatarMountState_36BC58::On_8011F860),
      on_114(this, &AvatarMountState_36BC58::On_801209BC),
      on_124(this, &AvatarMountState_36BC58::On_80120AA4),
      on_134(this, &AvatarMountState_36BC58::On_80120BB4),
      on_144(this, &AvatarMountState_36BC58::On_80121EB4),
      on_154(this, &AvatarMountState_36BC58::On_80121EB8),
      on_164(this, &AvatarMountState_36BC58::On_80121818)
{
}

// Is the avatar in a catapult?
int AvatarMountState_36BC58::AvatarState_v23() { return AvatarModeMount__IsCatapult(mode) != 0; }

// All but the stick are called when the button is pressed. on_144 and on_154 stay unused.
void AvatarMountState_36BC58::Init()
{
    AvatarInputMap& map = inputs;
    map.handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &on_F4;
    map.handlers[AVATAR_INPUT_X][AVATAR_INPUT_PRESSED] = &on_114;
    map.handlers[AVATAR_INPUT_L_X][AVATAR_INPUT_PRESSED] = &on_104;
    map.handlers[AVATAR_INPUT_B][AVATAR_INPUT_PRESSED] = &on_124;
    map.handlers[AVATAR_INPUT_Y][AVATAR_INPUT_PRESSED] = &on_134;
    map.stick = &on_164;
}

// What the avatar does not collide with: its mount.
ActorInterface* AvatarMountState_36BC58::AvatarState_v19()
{
    CActor* mount = mode->mount;
    if (mount) {
        if (IsType(mount, kClass_Simple)) return &(ActorInterface&)*(CSimple*)mount;
        if (IsType(mount, kClass_Catapult)) return (ActorInterface*)(CollisionInterface*)mount->collision;
    }
    return 0;
}

// Gets onto the creature or into the catapult. In a catapult the follow camera gets other distances; the old ones are kept for
// the end of the ride.
void AvatarMountState_36BC58::Begin()
{
    CAvatar__SetInputMap(avatar, &inputs);
    AnimPlayer__Rewind(&AvatarModeMount__GetMountInstance(mode)->players[0]);
    CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | EVENT_AVATAR_MOUNTED, 0, avatar, AvatarModeMount__GetMountEventHandler(mode));
    if (AvatarModeMount__IsMover(mode)) {
        CMover* mover = CAvatar__GetMount(mode);
        mover->pad = avatar->playerIndex;
        switch (mover->actorType) {
        case ACTOR_RHINO:
        default:
            CAvatar__StartAnimation(avatar, ANIM_MOUNT, 1, 1, 0, 1);
            break;
        case ACTOR_BOAR:
            CAvatar__StartAnimation(avatar, ANIM_MOUNT, 1, 1, 0, 1);
            CGameMgr__ShowHint(&gGame->hints, HINT_BOAR, 5.0f, 1);
            break;
        case ACTOR_PHOENIX:
            CAvatar__StartAnimation(avatar, ANIM_MOUNT, 1, 1, 0, 1);
            break;
        }
        mover->category |= kLayer00000002;
        CProtagonist__AttachTo(avatar, mover);
        mover->rider = (CMover*)(CActor*)avatar;
    } else {
        CEventDispatcher__Send((char*)&gEvents, EVENT_TO_LEVEL | EVENT_TO_ACTORS | EVENT_AVATAR_MOUNTED, 0, avatar, 0);
        CCatapult* catapult = AvatarModeMount__GetCatapult(mode);
        CCatapult__SetDriver(catapult, avatar->playerIndex);
        CAvatar__StartAnimation(avatar, ANIM_ENTER_CATAPULT, 1, 1, 0, 1);
        catapult->category |= kLayer00000002;
        CProtagonist__AttachTo(avatar, catapult);
        catapult->rider = avatar;
        gCameraMgr[avatar->playerIndex].blending = 1;
        FollowCamera* camera = FindFollowCamera(&avatar->camera->stack, kFollowCam);
        savedCamera[0] = camera->defaultDistance;
        FollowCamera__SetDistance(camera, 0, -5.0f, 3.39e+38f);
        savedCamera[1] = camera->defaultHeight;
        FollowCamera__SetHeight(camera, 0, 1.5f);
        savedCamera[2] = camera->defaultFocalHeight;
        FollowCamera__SetFocalHeight(camera, 0, 2.0f);
        gCameraMgr[avatar->playerIndex].blending = 0;
    }
    speed = 0.0f;
    inAction = 0;
    lean = 0.4f;
    targetLean = 0.4f;
    startTime = gTime.prevTime;
    hasActionAnimation = 0;
    if (AvatarModeMount__IsMover(mode)) {
        CMover* mover = CAvatar__GetMount(mode);
        if (mover->actorType == ACTOR_BOAR || mover->actorType == ACTOR_RHINO) {
            hasActionAnimation = 1;
            // The thwark goes into the hand.
            AvatarInventory__AddItem(avatar->inventory, ITEM_THWARK, 0, 1.0f);
            AvatarInventory__TakeInHand(avatar->inventory, ITEM_THWARK, 0);
        }
    }
    FollowCamera__SetFlags(FindFollowCamera(&gCameraMgr->stack, kFollowCam), kFollowSwingBehind);
    cameraSwinging = 0;
}
