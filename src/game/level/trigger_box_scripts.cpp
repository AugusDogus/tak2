// Script natives of the trigger boxes: groups of trigger instances, falls and drowning; and three flags of the avatar.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/script.h"
#include "game/variables.h"
#include "game/world.h"

// Trigger boxes that a script looked up by name, with null for those it took out again.
struct TriggerInstances {
    S32 count;
    GP(GP(CActor)) items;
};

static S32 triggerInstanceWords = 0;      // words in use by all TriggerInstances

static inline int IsSplitScreen(int level) {
    int split = 0;
    unsigned flags = gLevels[level].flags;
    if (flags & LEVEL_SPLIT_SCREEN) split = 1;
    else if (flags & LEVEL_SPLIT_SIDE_BY_SIDE) split = 1;
    return split;
}

extern "C" {
// The flag 8 is added when the avatar has paid juju for its attack (script flag 0x40000).
void Avatar__SetHitFlags(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopActor(ts, thread, 0);
    int flags = ts_PopInt(ts, thread);
    if (avatar->ts->scriptFlags & 0x40000) flags |= 8;
    avatar->hitFlags = flags;
}

void Avatar__GetHitFlags(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopActor(ts, thread, 0);
    ts_PushInt(ts, thread, avatar->hitFlags);
}

void Avatar__SetNoLedgeHang(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopActor(ts, thread, 1);
    int on = ts_PopInt(ts, thread);
    if (avatar) {
        if (!on) avatar->noLedgeHang = 0;
        else avatar->noLedgeHang = 1;
    }
}

// Lets the box of the script fire again.
void TriggerBox__Reset(ts_Actor* ts) { CTriggerBox__Reset((CTriggerBox*)(CActor*)ts->actorInfo.actor); }

// The same for the box that is the argument.
void TriggerBox__Reset2(ts_Actor* ts, int thread) { CTriggerBox__Reset((CTriggerBox*)ts_PopActor(ts, thread, 0)); }

// Pushes the TriggerInstances of the actors <name>1, <name>2 and so on, up to the first number that is missing.
void TriggerBox__CacheInstances(ts_Actor* ts, int thread) {
    int owned;
    char* baseName = ts_PopString(ts, thread, &owned);
    char name[0x100];
    int count = 0;
    for (;;) {
        int number = count + 1;
        sprintf(name, "%s%d", baseName, number);
        if (!CActorMgr__FindSimpleByName(name)) break;
        count = number;
    }
    if (!count) CmdCon__PrintError(gConsole, "Actor %s Cant find triggerbox instance(s) with basename: %s", ts->actorInfo.name, baseName);
    TriggerInstances* instances = new TriggerInstances;
    instances->count = count;
    instances->items = new CActor*[count];
    triggerInstanceWords += 1 + count;
    for (int i = 0; i < instances->count; i++) {
        sprintf(name, "%s%d", baseName, i + 1);
        CActor* actor = (CActor*)CActorMgr__FindSimpleByName(name);
        instances->items[i] = actor;
        actor->deathEvents |= EVENT_TO_ACTORS;
    }
    ts_PushInt(ts, thread, (int)instances);
    if (owned && baseName) delete[] baseName;
}

void TriggerBox__DestroyInstances(ts_Actor* ts, int thread) {
    TriggerInstances* instances = (TriggerInstances*)ts_PopInt(ts, thread);
    if (instances) {
        if (instances->items) delete[] instances->items;
        triggerInstanceWords -= 1 + instances->count;
        delete instances;
    }
}

// Sends an event to all of the instances.
void TriggerBox__TriggerInstances(ts_Actor* ts, int thread) {
    int event = ts_PopInt(ts, thread);
    TriggerInstances* instances = (TriggerInstances*)ts_PopInt(ts, thread);
    for (int i = 0; i < instances->count; i++) {
        if (instances->items[i]) CEventDispatcher__SendTo(&gEvents, event, 0, 0, instances->items[i]);
    }
}

// Takes an actor out of the instances.
void TriggerBox__PurgeInstances(ts_Actor* ts, int thread) {
    TriggerInstances* instances = (TriggerInstances*)ts_PopInt(ts, thread);
    CActor* actor = ts_PopActor(ts, thread, 0);
    if (instances) {
        for (int i = 0; i < instances->count; i++) {
            if (instances->items[i] == actor) instances->items[i] = 0;
        }
    }
}

void TriggerBox__SetEnabled(ts_Actor* ts, int thread) {
    CTriggerBox* box = (CTriggerBox*)ts_PopActor(ts, thread, 0);
    box->enabled = ts_PopInt(ts, thread) == 1;
    CSimple__UpdateCollisionMask(box);
}

// An actor fell out of the world. Arguments: the actor, the seconds until it is removed, and the point from which
// the camera watches an avatar fall, or null for where the camera is.
void TriggerBox__FallDie__Triggered(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    float delay = ts_PopFloat(ts, thread);
    if (!(fabsf(delay) >= 1e-7f)) delay = 0.1f;
    Vec3f* eye = (Vec3f*)ts_PopInt(ts, thread);
    CEventDispatcher__SendTo(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_FALL_DEATH, &delay, ts->actorInfo.actor, actor);
    if (!IsType(actor, kClass_Avatar)) return;
    if (gGame->cutscenePlayer->IsRunning()) return;
    if (!(delay >= 0.5f)) delay = 0.5f;
    if (gGame->IsTwoPlayerLevel(gWorld->setup->level) && !IsSplitScreen(gWorld->setup->level)) return;
    CCameraMgr* view = ((CAvatar*)actor)->camera;
    view->SetMode(kSpectatorCam);
    SpectatorCamera* camera = (SpectatorCamera*)(Camera*)view->stack.cur;
    SpectatorCamera__SetTarget(camera, actor);
    if (eye) SpectatorCamera__SetEye(camera, eye);
    else SpectatorCamera__SetEye(camera, &view->pos);
}

void TriggerBox__WaterDeath__Triggered(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopActor(ts, thread, 0);
    CAvatar__EnableControl(avatar, 0);
    CAvatar__StartAnimation(avatar, 0x3600, 1, 1, 0, 1);
    CEventDispatcher__Send(&gEvents, EVENT_TO_ACTORS | EVENT_TO_LEVEL | EVENT_AVATAR_DIED, 0, (CActor*)ts, 0);
    avatar->healthState = 3;
}
}
