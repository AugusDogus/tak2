// The script instance of an actor: setting it up, playing animations on it and choosing its animation table.
#define OWNS_8026F704
#include "game/functions.h"
#include "game/animation.h"
#include "game/script.h"

extern "C" void fn_8026F8BC(ts_Actor* ts, int player);

// Clears the instance. With a skeleton it gets a mixer that can hold `mixerEntries` animations.
extern "C" void Instance__Initialize(ts_Actor* ts, Skeleton* skeleton, int mixerEntries)
{
    memset(ts, 0, sizeof(ts_Actor));
    InstanceInfo* info = &ts->actorInfo;
    ts->self = ts;
    ts->info = info;
    if (skeleton) ts->mixer = (AnimMixer*)AnimMixer__Create(mixerEntries, (int)skeleton);
}

// Frees the mixer.
extern "C" void fn_8026F764(ts_Actor* ts)
{
    if (ts->mixer) fn_802B0D28(ts->mixer);
}

extern "C" Skeleton* fn_8026F790(ts_Actor* ts) { return ts->skeleton; }

// Flags of Instance__StartAnimation that are not in game/animation.h.
enum {
    kStartNoBlend = 0x20,           // starts at once instead of blending in over two frames
    kStartKeepCurrent = 0x80,       // the current animation stays, the new one is only set as the next
    kStartNoBlendIfSame = 0x4000    // no blending when the player already plays this animation
};

// Starts an animation on one of the four players. `arg` is handed to the function that applies it. With allGroups it moves
// every bone, not just the groups that the animation names.
extern "C" void Instance__StartAnimation(int arg, ts_Actor* ts, Animation* anim, int flags, int allGroups, int priority, int player)
{
    U32 groupMask = 0xFFFFFFFF;
    fn_8026F8BC(ts, player);
    if (allGroups == 0) groupMask = anim->groupMask;
    ts->players[player].next = anim;
    if (flags & kStartNoBlendIfSame) {
        if (ts->players[player].current == anim) flags |= kStartNoBlend;
        else flags &= ~kStartNoBlend;
    }
    if (!(flags & kStartKeepCurrent)) ts->players[player].current = anim;
    AnimPlayer* p = &ts->players[player];
    ts->players[player].flags = flags;
    fn_802B0364(p);
    if (flags & kAnimMirrored) groupMask = Instance__RemapBoneMask(groupMask, (int*)ts->skeleton->mirrorGroups);
    fn_802B102C(ts->mixer, (void*)fn_802AFDE8, arg, priority, groupMask, p, &ts->mixerEntries[player]);
}

// Starts an animation on player 1.
extern "C" void fn_8026F898(int arg, ts_Actor* ts, Animation* anim, int flags, int allGroups, int priority)
{
    Instance__StartAnimation(arg, ts, anim, flags, allGroups, priority, 1);
}

// Stops one player; its bones blend out over 20 ticks (two frames).
extern "C" void fn_8026F8BC(ts_Actor* ts, int player)
{
    AnimMixer__RemoveAnimation(ts->mixer, &ts->mixerEntries[player], 0x14);
}

// Stops player 1.
extern "C" void fn_8026F8F4(ts_Actor* ts) { fn_8026F8BC(ts, 1); }

extern "C" void fn_8026F918(Instance* inst, Vec3f* pos) { *pos = inst->mtx.Pos(); }

// Pauses or resumes one script thread, or all of them with -1.
extern "C" void fn_8026F95C(ts_Actor* ts, int paused, int thread)
{
    for (int i = 0; i < TS_THREAD_COUNT; i++) {
        ts_Thread* t = ts->threads[i];
        if (t && (thread == -1 || thread == i)) {
            if (paused) t->flags |= TS_PAUSED;
            else t->flags &= ~TS_PAUSED;
        }
    }
}

// Makes the animation table of a slot the active one.
extern "C" void fn_8026F9B8(ts_Actor* ts, int slot) { ts->animations = ts->animationSlots[slot]; }

extern "C" void fn_8026F9CC(ts_Actor* ts, int slot) { ts->animationSlots[slot] = 0; }
