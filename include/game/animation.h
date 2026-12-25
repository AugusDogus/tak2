#ifndef GAME_ANIMATION_H
#define GAME_ANIMATION_H
// Animation data, players, and the mixer that combines them into the pose of a skeleton.
// Frame positions are counted in ticks: 10 ticks per frame, 300 per second.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"

struct Skeleton;
struct AnimPlayer;
struct AnimMixerEntry;

// One key of a curve. The value is multiplied by the scale of the curve.
struct AnimKey {
    U16 time;
    S16 value;
};

// Curve of one component of a transform. Without keys, the scale is the constant value.
struct AnimCurve {
    U16 count;
    U16 current;                    // key found by the last lookup
    GP(AnimKey) keys;
    F32 scale;
};
SIZE_CHECK(AnimCurve, 0xC);

// Name and rest rotation of a bone in an animation file.
struct AnimJoint {
    char name[0x10];
    U16 group;                      // the bone group, as BoneDef::group; the game does not read it
    U16 unk_12;                     // 0 in all files
    F32 rotation[9];                // 3x3, row vectors
};
SIZE_CHECK(AnimJoint, 0x38);
OFFSET_CHECK(AnimJoint, rotation, 0x14);

// Components present in a track, in the order of its curves.
enum {
    kTrackPosition = 0x007,         // x, y, z
    kTrackScale = 0x038,
    kTrackRotation = 0x3C0          // quaternion x, y, z, w
};

// Curves of one bone in one animation.
struct AnimationTrack {
    U16 mask;                       // kTrack bits, one curve for each bit
    U16 bone;
    GP(AnimJoint) joint;
    GP(AnimCurve) curves;
};
SIZE_CHECK(AnimationTrack, 0xC);

// A sampled track: what AnimationTrack__Sample returns.
struct AnimSample {
    Vec3f pos;
    Vec3f scale;
    F32 rot[4];                     // quaternion

    AnimSample() {}
    // Without a movement: the position is 0, the scale s, no rotation.
    explicit AnimSample(float s)
    {
        pos.Set(0.0f, 0.0f, 0.0f);
        scale.Set(s, s, s);
        ((Vec3f*)rot)->Set(0.0f, 0.0f, 0.0f);
        rot[3] = 1.0f;
    }
};
SIZE_CHECK(AnimSample, 0x28);

// One animation.
struct Animation {
    char name[0x10];
    U16 length;                     // in frames
    U16 trackCount;
    GP(AnimationTrack) tracks;
    U32 groupMask;                  // bone groups that the animation moves: at least those of its joints
};
SIZE_CHECK(Animation, 0x1C);
OFFSET_CHECK(Animation, groupMask, 0x18);

// The animations of a motion file, reached by index.
struct AnimationTable {
    U16 count;
    U16 jointCount;
    GP(GP(Animation)) animations;
    GP(AnimJoint) joints;
};
SIZE_CHECK(AnimationTable, 0xC);

// Flags of an AnimPlayer; the script operations pass the same bits.
enum {
    kAnimPaused = 0x1,              // neither advanced nor applied
    kAnimBlending = 0x2,            // blendLeft counts down to `next`
    kAnimRemoveAtEnd = 0x4,
    kAnimChannelBlend = 0x8,        // the blend was started by the channel or the mixer, not by the player
    kAnimMirrored = 0x10,           // left and right bones exchanged
    kAnimNoBlend = 0x20,            // starts at once instead of blending in
    kAnimLoop = 0x40,               // starts again at the end, with the surplus ticks
    kAnimAdvanceInBlend = 0x80,     // the frame also advances while `current` blends into `next`
    kAnimManual = 0x800,            // time does not move it, AnimPlayer__SetFrameFraction does; it never ends
    kAnimFixedBlend = 0x1000,       // weight from `blend` instead of time
    kAnimClamp = 0x2000,            // stops at the last frame (or the first) once instead of passing it
    kAnimNoBlendIfSame = 0x4000,    // sets kAnimNoBlend if the player already has this animation, else clears it
    kAnimFirst = 0x8000             // first frame of a movement in its channel; bone chains start again from the pose
};

// State of one playing animation.
struct AnimPlayer {
    U16 frame;                      // in ticks
    S16 blendLeft;                  // in ticks
    S16 blend;                      // weight, 0x7FFF is 1.0
    S16 rate;                       // 8.8 fixed point
    U32 flags;                      // kAnim bits
    GP(Animation) current;
    GP(Animation) next;
};
SIZE_CHECK(AnimPlayer, 0x14);
OFFSET_CHECK(AnimPlayer, flags, 0x8);

// Applies an animation, or a procedural movement, to one bone group of a skeleton.
typedef void (*AnimGroupFunc)(int arg, Skeleton* skeleton, int group, AnimPlayer* player, int ticks);

// AnimPoseChannel::flags
enum {
    kChannelChanged = 0x1,          // still blending into a new movement
    kChannelApply = 0x2,
    kChannelFirst = 0x4             // kChannelApply was not set the last time
};

// What moves one bone group in the current frame.
struct AnimPoseChannel {
    GFN(void, func, (int arg, Skeleton* skeleton, int group, AnimPlayer* player, int ticks)); // an AnimGroupFunc
    S32 arg;
    GP(AnimPlayer) player;
    AnimPlayer state;               // 0x0C
    U16 flags;                      // 0x20: kChannel bits
    S16 ticks;
    U32 priority;                   // 0x24
    S16 blendLeft;
    char unk_2A[2];

    int Changed() const { return flags & kChannelChanged; }
};
SIZE_CHECK(AnimPoseChannel, 0x2C);
OFFSET_CHECK(AnimPoseChannel, priority, 0x24);

// The channels of a skeleton, one for each bone group.
struct AnimPose {
    U32 channelCount;
    GP(Skeleton) skeleton;
    GP(AnimPoseChannel) channels;
};
SIZE_CHECK(AnimPose, 0xC);

enum { kRemoveBlendTicks = 20 };    // what every caller of AnimMixer__RemoveAnimation passes

// One animation or procedural movement registered with a mixer.
struct AnimMixerEntry {
    U32 priority;                   // the lowest value comes first and keeps the bone groups it takes
    U32 pass;                       // pass in which it was applied last
    GFN(void, func, (int arg, Skeleton* skeleton, int group, AnimPlayer* player, int ticks)); // an AnimGroupFunc, 0 when free
    S32 arg;
    U32 groupMask;                  // 0x10
    GP(AnimPlayer) player;
    GP(GP(AnimMixerEntry)) handle;  // cleared when the entry is removed
};
SIZE_CHECK(AnimMixerEntry, 0x1C);

// Combines the registered animations of one skeleton.
struct AnimMixer {
    U32 count;
    GP(AnimPose) pose;
    U32 groupCount;
    GP(AnimMixerEntry) entries;
};
SIZE_CHECK(AnimMixer, 0x10);

extern "C" {
extern AnimSample gDefaultAnimSample;     // position 0, scale 1, no rotation
extern U32 gAnimMixerPass;            // number of the mixer pass
}

#endif
