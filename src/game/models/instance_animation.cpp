// The script instance of an actor: setting it up, playing animations on it and choosing its animation table.
#include "game/functions.h"
#include "game/animation.h"
#include "game/script.h"

// Clears the instance. With a skeleton it gets a mixer that can hold `mixerEntries` animations.
extern "C" void Instance__Initialize(ts_Actor* ts, Skeleton* skeleton, int mixerEntries)
{
    memset(ts, 0, sizeof(ts_Actor));
    InstanceInfo* info = &ts->actorInfo;
    ts->self = ts;
    ts->info = info;
    if (skeleton) ts->mixer = AnimMixer__Create(mixerEntries, skeleton);
}

// Frees the mixer.
extern "C" void Instance__DestroyMixer(ts_Actor* ts)
{
    if (ts->mixer) AnimMixer__Destroy(ts->mixer);
}

extern "C" Skeleton* Instance__GetSkeleton(ts_Actor* ts) { return ts->skeleton; }

// Starts an animation on one of the four players. flags: kAnim bits. `arg` is handed to the function that applies it. With
// allGroups it moves every bone, not just the groups that the animation names. Stopping the player clears the animation it was
// playing, so kAnimNoBlendIfSame does not find the same one after it here: the new one blends in. With
// kAnimAdvanceInBlend `current` is left as it is.
extern "C" void Instance__StartAnimation(int arg, ts_Actor* ts, Animation* anim, int flags, int allGroups, int priority, int player)
{
    U32 groupMask = 0xFFFFFFFF;
    Instance__StopAnimation(ts, player);
    if (allGroups == 0) groupMask = anim->groupMask;
    ts->players[player].next = anim;
    if (flags & kAnimNoBlendIfSame) {
        if (ts->players[player].current == anim) flags |= kAnimNoBlend;
        else flags &= ~kAnimNoBlend;
    }
    if (!(flags & kAnimAdvanceInBlend)) ts->players[player].current = anim;
    AnimPlayer* p = &ts->players[player];
    ts->players[player].flags = flags;
    AnimPlayer__Rewind(p);
    if (flags & kAnimMirrored) groupMask = Skeleton__MirrorGroupMask(groupMask, ts->skeleton->mirrorGroups);
    AnimMixer__AddAnimation(ts->mixer, AnimPlayer__Apply, arg, priority, groupMask, p, &ts->mixerEntries[player]);
}

// Starts an animation on player 1.
extern "C" void Instance__StartAnimation2(int arg, ts_Actor* ts, Animation* anim, int flags, int allGroups, int priority)
{
    Instance__StartAnimation(arg, ts, anim, flags, allGroups, priority, 1);
}

// Stops one player; its bones blend out over two frames.
extern "C" void Instance__StopAnimation(ts_Actor* ts, int player)
{
    AnimMixer__RemoveAnimation(ts->mixer, &ts->mixerEntries[player], kRemoveBlendTicks);
}

// Stops player 1.
extern "C" void Instance__StopAnimation2(ts_Actor* ts) { Instance__StopAnimation(ts, 1); }

extern "C" void Instance__GetPosition(Instance* inst, Vec3f* pos) { *pos = inst->mtx.Pos(); }

// Pauses or resumes one script thread, or all of them with -1.
extern "C" void Instance__SetScriptPaused(ts_Actor* ts, int paused, int thread)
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
extern "C" void Instance__SelectAnimationSlot(ts_Actor* ts, int slot) { ts->animations = ts->animationSlots[slot]; }

extern "C" void Instance__ClearAnimationSlot(ts_Actor* ts, int slot) { ts->animationSlots[slot] = 0; }

// These were dropped by the linker of the original, which kept their constants. The code is a guess.
extern "C" void Instance__Dropped1(ts_Actor* ts) { ts->mtx.SetIdentity(); }
extern "C" void Instance__Dropped2(ts_Actor* ts, const Vec3f* pos) { ts->mtx.SetTranslate(*pos); }
