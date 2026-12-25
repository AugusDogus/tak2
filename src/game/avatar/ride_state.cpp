// The state in which the avatar rides on a creature or in a catapult: setup and mounting.
#define OWNS_8011D3C0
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

extern "C" {
CMover* GetMountedMover(AvatarModeMount* mode) asm("CAvatar_GetMount");
CCatapult* GetMountedCatapult(AvatarModeMount* mode) asm("fn_8012A260");
FollowCamera* FindFollowCamera(CameraStack* stack, int type) asm("CameraList_Find");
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
int AvatarMountState_36BC58::AvatarState_v23() { return fn_8012A23C((char*)mode) != 0; }

// All but the stick are called when the button is pressed. on_144 and on_154 stay unused.
void AvatarMountState_36BC58::Init()
{
    AvatarInputMap& map = inputs;
    map.handlers[4][0] = &on_F4;
    map.handlers[5][0] = &on_114;
    map.handlers[6][0] = &on_104;
    map.handlers[0][0] = &on_124;
    map.handlers[2][0] = &on_134;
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
    fn_8010F194(avatar, &inputs);
    fn_802B0364(&((ts_Actor*)fn_8012A2BC((char*)mode))->players[0]);
    CEventDispatcher_Send((char*)&gEvents, EVENT_TO_ACTORS | EVENT_AVATAR_MOUNTED, 0, avatar, fn_8012A2F0((char*)mode));
    if (fn_8012A234(mode)) {
        CMover* mover = GetMountedMover(mode);
        mover->pad = avatar->playerIndex;
        switch (mover->actorType) {
        case ACTOR_RHINO:
        default:
            CAvatar_StartAnimation(avatar, 0x3200, 1, 1, 0, 1);
            break;
        case ACTOR_BOAR:
            CAvatar_StartAnimation(avatar, 0x3200, 1, 1, 0, 1);
            CGameMgr_ShowHint((char*)&gGame->hints, 52, 5.0f, 1);
            break;
        case ACTOR_PHOENIX:
            CAvatar_StartAnimation(avatar, 0x3200, 1, 1, 0, 1);
            break;
        }
        mover->category |= kLayer00000002;
        fn_80250BD4(avatar, mover);
        mover->rider = (CMover*)(CActor*)avatar;
    } else {
        CEventDispatcher_Send((char*)&gEvents, EVENT_TO_LEVEL | EVENT_TO_ACTORS | EVENT_AVATAR_MOUNTED, 0, avatar, 0);
        CCatapult* catapult = GetMountedCatapult(mode);
        fn_800E3D24(catapult, avatar->playerIndex);
        CAvatar_StartAnimation(avatar, 0x6800, 1, 1, 0, 1);
        catapult->category |= kLayer00000002;
        fn_80250BD4(avatar, catapult);
        catapult->rider = avatar;
        gCameraMgr[avatar->playerIndex].blending = 1;
        FollowCamera* camera = FindFollowCamera(&avatar->camera->stack, kFollowCam);
        savedCamera[0] = camera->defaultDistance;
        fn_800FE714(camera, 0, -5.0f, 3.39e+38f);
        savedCamera[1] = camera->defaultHeight;
        fn_800FE834(camera, 0, 1.5f);
        savedCamera[2] = camera->defaultFocalHeight;
        fn_800FE91C(camera, 0, 2.0f);
        gCameraMgr[avatar->playerIndex].blending = 0;
    }
    speed = 0.0f;
    unk_190 = 0;
    unk_188 = 0.4f;
    unk_18C = 0.4f;
    unk_1A0 = gTime.prevTime;
    unk_194 = 0;
    if (fn_8012A234(mode)) {
        CMover* mover = GetMountedMover(mode);
        if (mover->actorType == ACTOR_BOAR || mover->actorType == ACTOR_RHINO) {
            unk_194 = 1;
            // Item 5 goes into the hand.
            fn_8011B9B8(avatar->inventory, 5, 0, 1.0f);
            fn_8011B814(avatar->inventory, 5, 0);
        }
    }
    fn_800FC4C8(FindFollowCamera(&gCameraMgr->stack, kFollowCam), 0x5000000);
    unk_198 = 0;
}
