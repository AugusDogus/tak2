// Script natives of the rift levels and of the collision categories of actors.
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/floater.h"
#include "game/level.h"
#include "game/offset.h"
#include "game/script.h"
#include "game/world.h"

// Collision categories, named after the natives that set them.
enum CollisionCategory {
    CATEGORY_TERRAIN = 0x80000000,
    CATEGORY_PLAYER = 0x04000000,
    CATEGORY_NO_SUPPORT = 0x02000000,
    CATEGORY_ROAMER = 0x01000000,
    CATEGORY_ROPE = 0x00200000
};

static inline Vec3f Center(const CSimple* actor) { return actor->obbCenter; }

static inline Flags Add(const Flags& flags, U32 categories) {
    Flags sum(0);
    sum.v = flags.v | categories;
    return sum;
}

extern "C" {

// Forgets the last attack buttons that the avatar pressed, if it stands or runs.
void ClearAttackButtonComboArray(ts_Actor* ts) {
    CAvatar* self = (CAvatar*)(CActor*)ts->actorInfo.actor;
    if (self->mode == AVATAR_MODE_ROAM) {
        GP(AvatarMode)* modes = self->modes;
        if (AvatarModeRoam__GetStateId(modes[AVATAR_MODE_ROAM]) == AVATAR_ROAM_STANDARD)
            AvatarRoamStandard__PushComboButton(OFF(AvatarState*, modes[self->mode], 0x638), 0);
    }
}

// Arguments: the cannon that is told about the gunk that runs the script, and a number that is not used.
void Planetarium__GunkFuseRegisterHit(ts_Actor* ts, int thread) {
    CActor* cannon = ts_PopActor(ts, thread, 0);
    ts_PopInt(ts, thread);
    CPowerCannon__AddWatcher((CPowerCannon*)cannon, ts->actorInfo.actor);
}

// Arguments: avatar, rift, speed. Lets the avatar fly to the middle of the rift. In the levels with a catapult it leaves
// the catapult first, and at the Pandemonium Gates that breaks.
void RiftWorld_LaunchTakIntoRift(ts_Actor* ts, int thread) {
    int kind = 1;
    CAvatar* avatar = (CAvatar*)ts_PopActor(ts, thread, 0);
    CSimple* rift = (CSimple*)ts_PopActor(ts, thread, 0);
    float speed = ts_PopFloat(ts, thread);
    int level = gWorld->setup->level;
    if (level == LEVEL_ST2RR3) {
        kind = 2;
    } else if (level == LEVEL_ST1N4) {
        if (avatar->mode == AVATAR_MODE_MOUNT) {
            GP(AvatarMode)* modes = avatar->modes;
            if (AvatarModeMount__IsCatapult((AvatarModeMount*)(AvatarMode*)modes[AVATAR_MODE_MOUNT])) {
                CCatapult* catapult = (CCatapult*)AvatarModeMount__GetCatapult((AvatarModeMount*)(AvatarMode*)modes[avatar->mode]);
                CCatapult__EjectDriver(catapult);
                CCatapult__Break(catapult);
            }
        }
    } else if (level == LEVEL_ST2RAA) {
        if (avatar->mode == AVATAR_MODE_MOUNT) {
            GP(AvatarMode)* modes = avatar->modes;
            if (AvatarModeMount__IsCatapult((AvatarModeMount*)(AvatarMode*)modes[AVATAR_MODE_MOUNT])) CCatapult__EjectDriver((CCatapult*)AvatarModeMount__GetCatapult((AvatarModeMount*)(AvatarMode*)modes[avatar->mode]));
        }
    }
    CAvatar__UseGlideCamera(avatar, 0);
    Vec3f dir;
    avatar->interactMode.state.goal = Center(rift);
    dir = avatar->interactMode.state.goal - avatar->pos;
    dir.Normalize();
    avatar->interactMode.state.goalVelocity = dir * speed;
    avatar->interactMode.state.unk_278 = kind;
    AvatarInteractState__Start(&avatar->interactMode.state, 21);
    Vec3f& pos = avatar->pos;
    pos.y += 0.1f;
}

void RiftWorld__IsActorRiftKillFloater(ts_Actor* ts, int thread) {
    CSimple* actor = (CSimple*)ts_PopActor(ts, thread, 0);
    if (IsType(actor, kClass_Floater) && actor->actorType == ACTOR_RIFT_KILL_FLOATER) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}

// Pushes the first floater of that kind, or 0.
void RiftWorld__GetRiftKillCActor(ts_Actor* ts, int thread) {
    for (ActorListNode* node = gActorMgr->protagonists.head; node; node = gActorMgr->protagonists.Next(node)) {
        CSimple* actor = (CSimple*)(CActor*)node->actor;
        if (IsType(actor, kClass_Simple) && actor->actorType == ACTOR_RIFT_KILL_FLOATER) {
            ts_PushInt(ts, thread, (int)actor);
            return;
        }
    }
    ts_PushInt(ts, thread, 0);
}

void IsActorFloater(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    if (IsType(actor, kClass_Floater)) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}

// Arguments: floater, speed (-1000 changes nothing), whether a floater on a path gets that speed at once.
void SetFloaterParms(ts_Actor* ts, int thread) {
    CFloater* floater = (CFloater*)ts_PopActor(ts, thread, 0);
    float speed = ts_PopFloat(ts, thread);
    int atOnce = ts_PopInt(ts, thread);
    if (IsType(floater, kClass_Floater) && speed != -1000.0f) {
        if (floater->followingPath) {
            floater->PathFollower_v15(speed);
            if (atOnce) floater->PathFollower_v16(speed);
        } else {
            floater->moveSpeed = speed;
        }
    }
}

// The next natives add categories that the actor does not collide with (exclude) or does collide with (include).
void Protagonist__SetPositiveExcludeTerrain(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    actor->excludeMask = Add(actor->excludeMask, CATEGORY_TERRAIN);
}

void Protagonist__SetPositiveIncludeTerrain(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    actor->includeMask = Add(actor->includeMask, CATEGORY_TERRAIN);
}

void Protagonist__SetPositiveExcludeRoamer(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    actor->excludeMask = Add(actor->excludeMask, CATEGORY_ROAMER);
}

void Protagonist__SetPositiveIncludeRoamer(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    actor->includeMask = Add(actor->includeMask, CATEGORY_ROAMER);
}

void Protagonist__SetPositiveExcludePlayer(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    actor->excludeMask = Add(actor->excludeMask, CATEGORY_PLAYER);
}

void Protagonist__SetPositiveExcludeRope(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    actor->excludeMask = Add(actor->excludeMask, CATEGORY_ROPE);
}

void Protagonist__SetPositiveExcludeCharge(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    actor->excludeMask = Add(Add(Add(actor->excludeMask, CATEGORY_PLAYER), CATEGORY_TERRAIN), CATEGORY_ROAMER);
}

// The actor also stops being pushed out of others.
void Protagonist__SetPositiveExcludeRiftKill(ts_Actor* ts, int thread) {
    CMover* mover = (CMover*)ts_PopActor(ts, thread, 0);
    mover->excludeMask = Add(Add(mover->excludeMask, CATEGORY_ROPE), CATEGORY_TERRAIN);
    mover->noDisplace = 1;
}

// Whether others can stand on the actor.
void Protagonist__ClearCategoryNoSupport(ts_Actor* ts, int thread) {
    ts_PopActor(ts, thread, 0)->category.v &= ~CATEGORY_NO_SUPPORT;
}

void Protagonist__SetCategoryNoSupport(ts_Actor* ts, int thread) {
    ts_PopActor(ts, thread, 0)->category.v |= CATEGORY_NO_SUPPORT;
}
}
