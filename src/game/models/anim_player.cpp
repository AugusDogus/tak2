// Animation players: time, rate and blending, and how an animation is applied to the bones of a group.
#include "game/functions.h"
#include "game/animation.h"
#include "game/model.h"
#include "math/quat.h"

// Slightly more than 10, so that a whole number of frames is not rounded down to the tick before.
#define TICKS_PER_FRAME 10.000001f

// A matrix without its scale.
struct RotTrans {
    Quat rot;
    Vec3f pos;
};

extern "C" {

// Length in ticks.
unsigned short Animation__GetLength(Animation* animation) { return (int)((float)(int)animation->length * TICKS_PER_FRAME); }

// Length in frames.
unsigned short Animation__GetFrameCount(Animation* animation) { return animation->length; }

// Sets the place, from 0 to 1, of an animation with kAnimManual. Others are left alone.
void AnimPlayer__SetFrameFraction(AnimPlayer* player, float fraction) {
    if (player->current) {
        if (player->flags & kAnimManual) {
            unsigned length = Animation__GetLength(player->current);
            AnimPlayer__SetTicks(player, (int)((float)length * fraction));
        }
    }
}

// Sets the position in ticks.
void AnimPlayer__SetTicks(AnimPlayer* player, unsigned short ticks) { player->frame = ticks; }

// Sets the position in frames.
void AnimPlayer__SetFrame(AnimPlayer* player, int frame) { player->frame = (int)((float)frame * TICKS_PER_FRAME); }

// The position in frames.
unsigned short AnimPlayer__GetFrame(AnimPlayer* player) { return (int)((float)(unsigned)player->frame * 0.1f); }

// The position in ticks.
unsigned short AnimPlayer__GetTicks(AnimPlayer* player) { return player->frame; }

// Dropped by the linker of the original, which kept its constants. The code is a guess.
float AnimPlayer__Dropped1(AnimPlayer* player) { return (float)(unsigned)player->frame - 1.0f; }

// Advances the blend or, without one, the animation unless it has kAnimManual. kAnimClamp stops at the ends, unless the last
// position was within a frame of the end already.
void AnimPlayer__Advance(AnimPlayer* player, int ticks) {
    int step = AnimPlayer__ScaleTicks(player, ticks);
    if (!AnimPlayer__FinishBlend(player)) {
        if (player->flags & kAnimAdvanceInBlend) player->frame += step;
        player->blendLeft -= (int)__builtin_fabs((double)step);
        if (AnimPlayer__FinishBlend(player)) player->flags &= ~kAnimBlending;
    } else if (!(player->flags & kAnimManual)) {
        int frame = player->frame + step;
        if (player->flags & kAnimClamp) {
            if (player->rate < 0) {
                if (frame < 0 && !((float)(int)player->frame <= TICKS_PER_FRAME)) frame = 0;
            } else {
                int length = Animation__GetLength(player->current);
                if (frame > length && !((float)(int)player->frame >= (float)length - TICKS_PER_FRAME)) frame = length;
            }
        }
        player->frame = frame;
    }
}

// Sets the rate; 1 is the normal speed.
void AnimPlayer__SetRate(AnimPlayer* player, float rate) { player->rate = (int)(rate * 256.0f); }

// Dropped by the linker of the original, which kept its constants. The code is a guess.
float AnimPlayer__Dropped2(AnimPlayer* player) { return (float)player->rate * (1.0f / 256.0f); }

// Sets the weight for kAnimFixedBlend, 0 to 1.
void AnimPlayer__SetBlend(AnimPlayer* player, float weight) { player->blend = (int)(weight * 32767.0f); }

// Dropped by the linker of the original, which kept its constants. The code is a guess.
float AnimPlayer__Dropped3(AnimPlayer* player) { return (float)(unsigned)player->blendLeft * (1.0f / 32767.0f); }

// Ticks multiplied by the rate, limited to 16 bits.
short AnimPlayer__ScaleTicks(AnimPlayer* player, int ticks) {
    int scaled = (ticks * player->rate) >> 8;
    if (scaled > 0x7FFF) scaled = 0x7FFF;
    if (scaled < -0x8000) scaled = -0x8000;
    return scaled;
}

// Whether a player has no animation or has reached its end.
int AnimPlayer__IsFinished(AnimPlayer* player) {
    if ((player && !player->current) ||
        (!(player->flags & (kAnimManual | kAnimBlending)) && player->frame >= Animation__GetLength(player->current)))
        return 1;
    return 0;
}

// Returns 0 while a blend from another animation runs. Otherwise makes `next` the current animation and returns 1.
int AnimPlayer__FinishBlend(AnimPlayer* player) {
    if (player) {
        if (player->flags & kAnimBlending) {
            if (player->blendLeft > 0) {
                if (player->current) return 0;
            }
        }
    }
    player->current = player->next;
    return 1;
}

// Starts a blend that takes a number of frames.
void AnimPlayer__StartBlend(AnimPlayer* player, unsigned frames) {
    unsigned ticks = (unsigned)(frames * TICKS_PER_FRAME);
    if (ticks > 0x7FFF) player->blendLeft = 0x7FFF;
    else player->blendLeft = ticks;
    player->flags |= kAnimBlending;
}

// Goes back to the start.
void AnimPlayer__Rewind(AnimPlayer* player) { player->frame = 0; }

// The name of the bone on the other side, or the name itself when it has none.
const char* Instance__GetMirroredBoneName(const char* name, BoneMirrorTable* mirror) {
    if (mirror) {
        for (unsigned i = 0; i < mirror->count; i++) {
            if (strncmp(name, mirror->pairs[i].left, 16) == 0) return mirror->pairs[i].right;
            if (strncmp(name, mirror->pairs[i].right, 16) == 0) return mirror->pairs[i].left;
        }
    }
    return name;
}

// The value of BoneGroup::boundAnimation for an animation.
static inline unsigned BindingKey(Animation* animation, unsigned flags) {
    if (flags & kAnimMirrored) return (unsigned)animation | 1;
    return (unsigned)animation;
}

// Finds the tracks of an animation for the bones of a group and takes over its rest pose, unless that is already done.
void Instance__BindAnimationTracks(Animation* animation, Skeleton* skeleton, int group, unsigned flags) {
    if (skeleton->groups[group].boundAnimation != BindingKey(animation, flags)) {
        for (Bone* bone = skeleton->groups[group].first; bone; bone = bone->nextInGroup) {
            const char* name;
            if (flags & kAnimMirrored) name = Instance__GetMirroredBoneName(bone->def->name, skeleton->mirror);
            else name = bone->def->name;
            bone->track = AnimationData__FindTrack(animation, name);
            if (bone->track) Bone__SetRestRotation(bone, (Mat33*)bone->track->joint->rotation);
        }
        BoneGroup* groups = skeleton->groups;
        groups[group].boundAnimation = BindingKey(animation, flags);
    }
}

// Vec3f::Length with one reference more, which Instance__BlendAnimation needs.
static inline float Length(const Vec3f& v) { return sqrtf((v * v).Ref().Ref().Sum()); }

static inline int IsIdentity(const Mtx44& a) {
    return a.m[0][0] == 1.0f && a.m[0][1] == 0.0f && a.m[0][2] == 0.0f && a.m[0][3] == 0.0f
        && a.m[1][0] == 0.0f && a.m[1][1] == 1.0f && a.m[1][2] == 0.0f && a.m[1][3] == 0.0f
        && a.m[2][0] == 0.0f && a.m[2][1] == 0.0f && a.m[2][2] == 1.0f && a.m[2][3] == 0.0f
        && a.m[3][0] == 0.0f && a.m[3][1] == 0.0f && a.m[3][2] == 0.0f && a.m[3][3] == 1.0f;
}

// Moves the bones of a group from their present pose towards that of an animation at `time`, by the share num / den.
// Bone 0 only turns back to its rest pose.
void Instance__BlendAnimation(Animation* animation, Skeleton* skeleton, int time, int num, int den, unsigned flags, int group) {
    float t = (float)num / (float)den;
    if (t <= 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    float rest = 1.0f - t;
    Instance__BindAnimationTracks(animation, skeleton, group, flags);
    for (Bone* bone = skeleton->groups[group].first; bone; bone = bone->nextInGroup) {
        Mtx44 identity;
        RotTrans from;
        RotTrans to;
        RotTrans blended;
        if (bone->b.id == 0) {
            if (!IsIdentity(bone->local) && !(bone->flags & kBoneNoRest)) {
                Matrix__DecomposeRotTrans(&bone->local, &from);
                identity.SetIdentity();
                Matrix__DecomposeRotTrans(&identity, &to);
                Quat__LerpShortest(&from.rot, &to.rot, t, &blended.rot);
                Quat__ToMatrix(&blended.rot, &bone->local);
                Bone__MarkTransformDirty(bone);
            }
        } else {
            Mtx44 present;
            Mtx44 target;
            Mtx44 result;
            Bone__GetParentSpaceMatrix(bone, &present);
            Matrix__DecomposeRotTrans(&present, &from);
            Vec3f presentScale;
            Vec3f scale = present.Row(0);
            const Vec3f& right = scale;
            presentScale.Set(Length(right), Length(present.Row(1)), Length(present.Row(2)));
            if (bone->track) {
                Bone__SampleTrack(bone->track, bone, &bone->local, time, (flags >> 4) & 1, &scale);     // kAnimMirrored
            } else {
                bone->local.SetIdentity();
                scale.Set(1.0f, 1.0f, 1.0f);
            }
            Bone__GetParentSpaceMatrix(bone, &target);
            Matrix__DecomposeRotTrans(&target, &to);
            Quat__SlerpShortest(&from.rot, &to.rot, t, &blended.rot);
            Quat__ToMatrix(&blended.rot, &result);
            Vec3f pos(from.pos.x * rest + to.pos.x * t, from.pos.y * rest + to.pos.y * t, from.pos.z * rest + to.pos.z * t);
            Vec3f blendedScale = presentScale * rest + scale * t;
            result.SetPos(pos);
            result.PreScale(blendedScale);
            Bone__SetParentSpaceMatrix(bone, &result);
        }
    }
}

// Puts the bones of a group into the pose of an animation at a time in ticks. Bones without a track get their rest pose.
void Instance__ApplyAnimation(Animation* animation, Skeleton* skeleton, int time, int group, unsigned flags) {
    Instance__BindAnimationTracks(animation, skeleton, group, flags);
    for (Bone* bone = skeleton->groups[group].first; bone; bone = bone->nextInGroup) {
        if (bone->track) {
            Bone__SampleTrack(bone->track, bone, &bone->local, time, !!(flags & kAnimMirrored), 0);
            Bone__MarkTransformDirty(bone);
        } else {
            Bone__ResetTransform(bone);
        }
    }
}

// Splits a matrix into rotation and translation.
void Matrix__DecomposeRotTrans(Mtx44* m, RotTrans* out) {
    Quat__FromMatrix(m, &out->rot);
    Vec3f& pos = out->pos;
    pos.x = m->m[3][0];
    pos.y = m->m[3][1];
    pos.z = m->m[3][2];
}

}
