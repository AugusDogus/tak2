// The pose of a skeleton while it is put together: one channel for each bone group, holding what moves the group.
#define OWNS_802AF964
#include "game/functions.h"
#include "game/animation.h"
#include "game/model.h"

// Ticks over which a channel blends into a new movement.
enum { kChannelBlendTicks = 20 };

// AnimPoseChannel::flags
enum {
    kChannelChanged = 0x1,          // still blending into a new movement
    kChannelApply = 0x2,
    kChannelFirst = 0x4             // kChannelApply was not set the last time
};

// More flags of an AnimPlayer.
enum {
    kAnimChannelBlend = 0x8,        // the blend was started by the channel or the mixer
    kAnimNoChannelBlend = 0x20,
    kAnimFirst = 0x8000             // copy of kChannelFirst
};

extern "C" {
void AnimPose__ResetAllChannels(AnimPose* pose);
void AnimPose__ResetChannels(AnimPose* pose, unsigned groupMask, int blendTicks);
void AnimPlayer__Advance(AnimPlayer* player, int ticks);
short Animation__ApplyRate(AnimPlayer* player, int ticks);
void Instance__ApplyAnimation(Animation* animation, Skeleton* skeleton, int time, int group, unsigned flags);
void Instance__BlendAnimation(Animation* animation, Skeleton* skeleton, int time, int num, int den, unsigned flags, int group);

AnimPose* AnimPose__Create(Skeleton* skeleton) {
    AnimPose* pose = (AnimPose*)MemAlloc(sizeof(AnimPose), 8);
    AnimPoseChannel* channels = (AnimPoseChannel*)MemAlloc(skeleton->groupCount * sizeof(AnimPoseChannel), 8);
    pose->channels = channels;
    pose->skeleton = skeleton;
    pose->channelCount = skeleton->groupCount;
    AnimPose__ResetAllChannels(pose);
    return pose;
}

// Frees a pose.
void AnimPose__Destroy(AnimPose* pose) {
    MemFree(pose->channels);
    MemFree(pose);
}

// Moves the bones of every channel and advances its player. A channel that changed works on its own copy of the player
// until the blend is over.
void AnimPose__Apply(AnimPose* pose) {
    int moved = 0;
    AnimPoseChannel* channels = pose->channels;
    for (unsigned i = 0; i < pose->channelCount; i++) {
        if (channels[i].func) {
            if (channels[i].flags & kChannelChanged) {
                if (!(channels[i].state.flags & (kAnimBlending | kAnimNoChannelBlend))) {
                    if (channels[i].blendLeft <= 0) {
                        channels[i].flags &= ~kChannelChanged;
                        channels[i].state.flags &= ~(kAnimBlending | kAnimChannelBlend);
                    } else {
                        channels[i].state.flags |= kAnimBlending | kAnimChannelBlend;
                        channels[i].state.blendLeft = channels[i].blendLeft;
                        channels[i].blendLeft -= channels[i].ticks;
                    }
                } else {
                    channels[i].flags &= ~kChannelChanged;
                }
            }
            if (channels[i].flags & kChannelApply) {
                if (channels[i].flags & kChannelFirst) channels[i].state.flags |= kAnimFirst;
                else channels[i].state.flags &= ~kAnimFirst;
                channels[i].Func()(channels[i].arg, pose->skeleton, (U8)i, &channels[i].state, channels[i].ticks);
                moved = 1;
            }
            if (channels[i].player && !channels[i].Changed()) *channels[i].player = channels[i].state;
            else AnimPlayer__Advance(&channels[i].state, channels[i].ticks);
        }
    }
    if (moved || pose->skeleton->dirty) Bone__UpdateTransform(pose->skeleton);
}

// Resets all channels.
void AnimPose__ResetAllChannels(AnimPose* pose) { AnimPose__ResetChannels(pose, 0xFFFFFFFF, 0); }

// Lets every channel be claimed again, whatever the priority.
void AnimPose__ClearBoneChannels(AnimPose* pose) {
    AnimPoseChannel* channels = pose->channels;
    for (unsigned i = 0; i < pose->channelCount; i++) channels[i].priority = 0xFFFFFFFF;
}

static inline int ScaleTicks(AnimPlayer* player, int ticks) {
    if (!player) return ticks;
    return Animation__ApplyRate(player, ticks);
}

// Gives the channels of a group mask to a movement, except those that one with a lower priority value has claimed.
void AnimPose__SetChannels(AnimPose* pose, unsigned groupMask, AnimGroupFunc func, int arg, AnimPlayer* player, unsigned priority,
                 int ticks, int apply) {
    AnimPoseChannel* channels = pose->channels;
    ticks = ScaleTicks(player, ticks);
    unsigned bit = 1;
    for (unsigned i = 0; i < pose->channelCount; i++, bit <<= 1) {
        if ((bit & groupMask) && (!channels[i].func || channels[i].priority >= priority)) {
            if (channels[i].func != (void*)func || channels[i].player != player) {
                channels[i].flags = kChannelChanged;
                channels[i].blendLeft = kChannelBlendTicks;
            }
            channels[i].func = (void*)func;
            channels[i].arg = arg;
            channels[i].priority = priority;
            channels[i].player = player;
            channels[i].ticks = ticks;
            channels[i].flags &= ~kChannelFirst;
            if (apply) {
                if (!(channels[i].flags & kChannelApply)) channels[i].flags |= kChannelFirst;
                channels[i].flags |= kChannelApply;
            } else {
                channels[i].flags &= ~kChannelApply;
            }
            if (player) channels[i].state = *player;
        }
    }
}

// Takes the movement away from the channels of a group mask. The next one blends in over blendTicks.
void AnimPose__ResetChannels(AnimPose* pose, unsigned groupMask, int blendTicks) {
    AnimPoseChannel* channel = pose->channels;
    unsigned bit = 1;
    for (unsigned i = 0; i < pose->channelCount; i++, channel++, bit <<= 1) {
        if (bit & groupMask) {
            channel->func = 0;
            channel->flags = kChannelChanged;
            channel->blendLeft = blendTicks;
            channel->priority = 0xFFFFFFFF;
            channel->state.flags = 0;
        }
    }
}

// The mask of the groups on the other side. mirrorGroups has an entry for each of the 32 bits.
unsigned Instance__RemapBoneMask(unsigned groupMask, U32* mirrorGroups) {
    unsigned mirrored = 0;
    for (int i = 0; i < 32; i++) {
        if (groupMask & (1 << i)) mirrored |= 1 << *mirrorGroups;
        mirrorGroups++;
    }
    return mirrored;
}

// AnimGroupFunc that plays the animation of an AnimPlayer.
void AnimPlayer__Apply(int arg, Skeleton* skeleton, int group, AnimPlayer* player, int ticks) {
    int flags = player->flags;
    if (!(flags & kAnimPaused)) {
        if (flags & kAnimBlending)
            Instance__BlendAnimation(player->next, skeleton, player->frame, ticks, player->blendLeft, flags, group);
        else if (flags & kAnimFixedBlend)
            Instance__BlendAnimation(player->next, skeleton, player->frame, player->blend, 0x7FFF, flags, group);
        else
            Instance__ApplyAnimation(player->current, skeleton, player->frame, group, flags);
    }
}

}
