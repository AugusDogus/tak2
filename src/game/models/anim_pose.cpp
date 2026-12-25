// The pose of a skeleton while it is put together: one channel for each bone group, holding what moves the group.
#include "game/functions.h"
#include "game/animation.h"
#include "game/model.h"

// Ticks over which a channel blends into a new movement.
enum { kChannelBlendTicks = 20 };

extern "C" {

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

// Moves the bones of every channel. The channels work on copies of their players, which go back to the players except while a
// channel blends into a new movement; such a copy, and that of a channel without a player, is advanced here.
void AnimPose__Apply(AnimPose* pose) {
    int moved = 0;
    AnimPoseChannel* channels = pose->channels;
    for (unsigned i = 0; i < pose->channelCount; i++) {
        if (channels[i].func) {
            if (channels[i].flags & kChannelChanged) {
                if (!(channels[i].state.flags & (kAnimBlending | kAnimNoBlend))) {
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
                channels[i].func(channels[i].arg, pose->skeleton, (U8)i, &channels[i].state, channels[i].ticks);
                moved = 1;
            }
            if (channels[i].player && !channels[i].Changed()) *channels[i].player = channels[i].state;
            else AnimPlayer__Advance(&channels[i].state, channels[i].ticks);
        }
    }
    if (moved || pose->skeleton->dirty) Skeleton__UpdateTransforms(pose->skeleton);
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
    return AnimPlayer__ScaleTicks(player, ticks);
}

// Gives the channels of a group mask to a movement, except those that one with a lower priority value has claimed.
void AnimPose__SetChannels(AnimPose* pose, unsigned groupMask, AnimGroupFunc func, int arg, AnimPlayer* player, unsigned priority,
                 int ticks, int apply) {
    AnimPoseChannel* channels = pose->channels;
    ticks = ScaleTicks(player, ticks);
    unsigned bit = 1;
    for (unsigned i = 0; i < pose->channelCount; i++, bit <<= 1) {
        if ((bit & groupMask) && (!channels[i].func || channels[i].priority >= priority)) {
            if (channels[i].func != func || channels[i].player != player) {
                channels[i].flags = kChannelChanged;
                channels[i].blendLeft = kChannelBlendTicks;
            }
            channels[i].func = func;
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
unsigned Skeleton__MirrorGroupMask(unsigned groupMask, U32* mirrorGroups) {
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
