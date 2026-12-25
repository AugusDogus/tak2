// The mixer of a skeleton: the list of its animations and procedural movements, applied in the order of their priority.
#define OWNS_802AF964
#include "game/functions.h"
#include "game/animation.h"
#include "game/model.h"

enum {
    kProfileAnimMixer = 13,         // section of the profiler
    kRemoveBlendTicks = 20          // blend after the end of an animation
};

// More flags of an AnimPlayer.
enum {
    kAnimChannelBlend = 0x8,        // the blend was started by the channel or the mixer
    kAnimNoChannelBlend = 0x20
};

extern "C" {
AnimPose* AnimPose__Create(Skeleton* skeleton);
void AnimPose__Destroy(AnimPose* pose);
void AnimPose__Apply(AnimPose* pose);
void AnimPose__ClearBoneChannels(AnimPose* pose);
void AnimPose__SetChannels(AnimPose* pose, unsigned groupMask, void* func, int arg, AnimPlayer* player, unsigned priority, int ticks,
                 int apply);
void AnimPose__ResetChannels(AnimPose* pose, unsigned groupMask, int blendTicks);
int Animation__GetLength(Animation* animation);
void AnimPlayer__Advance(AnimPlayer* player, int ticks);
void AnimPlayer__SetRate(AnimPlayer* player, float rate);
int Animation__IsFinished(AnimPlayer* player);
int AnimPlayer__StartBlend(AnimPlayer* player, unsigned frames);
AnimMixerEntry* AnimMixer__TakeNextEntry(AnimMixer* mixer, unsigned pass, int fixedBlend);
int AnimMixerEntry__IsFree(AnimMixerEntry* entry);
void AnimMixer__RemoveAnimation(AnimMixer* mixer, AnimMixerEntry** handle, int blendTicks);

AnimMixer* AnimMixer__Create(int count, Skeleton* skeleton) {
    int size = count * sizeof(AnimMixerEntry);
    AnimMixer* mixer = (AnimMixer*)MemAlloc(sizeof(AnimMixer), 8);
    AnimMixerEntry* entries = (AnimMixerEntry*)MemAlloc(size, 8);
    memset(entries, 0, size);
    mixer->entries = entries;
    mixer->count = count;
    mixer->groupCount = skeleton->groupCount;
    mixer->pose = AnimPose__Create(skeleton);
    return mixer;
}

// Frees a mixer.
void AnimMixer__Destroy(AnimMixer* mixer) {
    if (mixer) {
        AnimPose__Destroy(mixer->pose);
        MemFree(mixer->entries);
        MemFree(mixer);
    }
}

// Advances all animations and poses the skeleton. Those with kAnimFixedBlend are applied over the finished pose of the
// others. Without `apply` the bones stay as they are. Returns whether there was anything to play.
int AnimMixer__Update(AnimMixer* mixer, int ticks, int apply) {
    Profiler__Start(kProfileAnimMixer);
    int playing = 0;
    AnimPose__ClearBoneChannels(mixer->pose);
    lbl_80405844++;
    AnimMixerEntry* entry;
    while ((entry = AnimMixer__TakeNextEntry(mixer, lbl_80405844, 0)) != 0) {
        AnimPose__SetChannels(mixer->pose, entry->groupMask, entry->func, entry->arg, entry->player, entry->priority, ticks, apply);
        playing = 1;
    }
    AnimPose* overlay = 0;
    AnimPose__Apply(mixer->pose);
    lbl_80405844++;
    AnimPose__ClearBoneChannels(mixer->pose);
    while ((entry = AnimMixer__TakeNextEntry(mixer, lbl_80405844, 1)) != 0) {
        if (!overlay) overlay = AnimPose__Create(mixer->pose->skeleton);
        AnimPose__SetChannels(overlay, entry->groupMask, entry->func, entry->arg, entry->player, entry->priority, ticks, apply);
        playing = 1;
    }
    if (overlay) {
        AnimPose__Apply(overlay);
        AnimPose__Destroy(overlay);
    }
    for (unsigned i = 0; i < mixer->count; i++) {
        AnimMixerEntry* e = &mixer->entries[i];
        if (e->func && e->player && !(e->player->flags & kAnimPaused)) {
            AnimPlayer__Advance(e->player, ticks);
            if (Animation__IsFinished(e->player)) {
                unsigned flags = e->player->flags;
                if (flags & kAnimKeepFrame) {
                    if (ticks < 0) e->player->frame = Animation__GetLength(e->player->current);
                    else e->player->frame = e->player->frame - Animation__GetLength(e->player->current);
                } else if (flags & kAnimRemoveAtEnd) {
                    AnimMixer__RemoveAnimation(mixer, e->handle, kRemoveBlendTicks);
                }
            }
        }
    }
    Profiler__Stop(kProfileAnimMixer);
    return playing;
}

// The entry with the lowest priority value that this pass has not applied yet, with or without kAnimFixedBlend.
// Marks it as applied.
AnimMixerEntry* AnimMixer__TakeNextEntry(AnimMixer* mixer, unsigned pass, int fixedBlend) {
    AnimMixerEntry* best = 0;
    unsigned lowest = 0xFFFFFFFF;
    AnimMixerEntry* entries = mixer->entries;
    for (unsigned i = 0; i < mixer->count; i++) {
        if (entries[i].func && entries[i].pass != pass) {
            unsigned priority = entries[i].priority;
            if (priority <= lowest) {
                if (entries[i].player) {
                    if (fixedBlend) {
                        if (entries[i].player->flags & kAnimFixedBlend) { lowest = priority; best = &entries[i]; }
                    } else {
                        if (!(entries[i].player->flags & kAnimFixedBlend)) { lowest = priority; best = &entries[i]; }
                    }
                } else {
                    if (!fixedBlend) { lowest = priority; best = &entries[i]; }
                }
            }
        }
    }
    if (best) best->pass = pass;
    return best;
}

// Registers a movement for a mask of bone groups; player may be 0. The animation starts at normal speed with a blend of
// 2 frames. Returns 0 when the mixer is full.
int AnimMixer__AddAnimation(AnimMixer* mixer, void* func, int arg, int priority, int groupMask, AnimPlayer* player,
                GP(AnimMixerEntry)* handle) {
    if (mixer) {
        for (unsigned i = 0; i < mixer->count; i++) {
            if (AnimMixerEntry__IsFree(&mixer->entries[i])) {
                mixer->entries[i].priority = priority;
                mixer->entries[i].func = func;
                mixer->entries[i].arg = arg;
                mixer->entries[i].groupMask = groupMask;
                mixer->entries[i].player = player;
                mixer->entries[i].handle = handle;
                *handle = &mixer->entries[i];
                if (player) {
                    AnimPlayer__SetRate(player, 1.0f);
                    if (!(player->flags & kAnimNoChannelBlend)) {
                        AnimPlayer__StartBlend(player, 2);
                        player->next = player->current;
                        player->flags |= kAnimChannelBlend;
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}

// Whether an entry is free.
int AnimMixerEntry__IsFree(AnimMixerEntry* entry) {
    if (entry) return entry->func == 0;
    return 1;
}

// Frees the entry of a handle and clears the handle. Its bone groups blend into what follows over blendTicks.
void AnimMixer__RemoveAnimation(AnimMixer* mixer, GP(AnimMixerEntry)* handle, int blendTicks) {
    AnimMixerEntry* entry = *handle;
    if (entry) {
        if (!AnimMixerEntry__IsFree(entry)) {
            AnimPlayer* player = (*handle)->player;
            if (player) player->current = 0;
            (*handle)->func = 0;
            AnimPose__ResetChannels(mixer->pose, (*handle)->groupMask, blendTicks);
            *(*handle)->handle = 0;
            if (*handle) *handle = 0;
        }
    }
}

}
