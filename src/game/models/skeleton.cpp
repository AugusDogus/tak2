// Bones and skeletons: the transforms of the bones, which of them are out of date, and lookups by name or number.
//
// Bone::local moves a bone within the space of the model: it is the identity in the rest pose. Bone::world is the
// product of the local transforms up to the root, so BoneDef::bind * world places the bone itself in model space.
//
// Some functions are declared int but have no result: their callers expect one and ignore it.
#define OWNS_802ABEEC
#include "game/functions.h"
#include "game/animation.h"
#include "game/model.h"
#include "math/geom.h"
#include "math/quat.h"

// Bone::b.scale of a bone in its normal size.
enum { kBoneFullScale = 0x20 };

// Bone::flags as a bit field.
struct BoneFlagBits {
    U32 unk_0 : 10;
    U32 noRest : 1;                 // kBoneNoRest
    U32 unk_11 : 21;
};

// Counters of the renderer for the statistics on the screen.
struct RenderStats {
    char unk_00[0x7C];
    S32 bonesComputed;              // 0x7C
    S32 bonesUpdated;               // 0x80
    S32 bonesRendered;              // 0x84
};

extern "C" {
extern RenderStats lbl_803D6B0C;
int AnimationTrack__Sample(AnimSample* out, AnimationTrack* track, int time, int mirrored);
void Bone__ResetHierarchy(Bone* bone);
void Bone__MarkHierarchyDirty(Bone* bone);
void Bone__ResetTransform(Bone* bone);
void Bone__UpdateTransform(Skeleton* skeleton);
void Bone__UpdateHierarchy(Bone* bone);
void Bone__UpdateFollow(Bone* bone);
}

static inline void Transpose(Mat33& m) {
    Mat33 t;
    t.SetTransposed(m);
    m = t;
}

// The world transform of the bone and of all below it has to be computed again.
static inline void MarkDirty(Bone* bone) {
    if (!(bone->flags & kBoneDirty)) {
        bone->flags |= kBoneDirty;
        if (bone->child) Bone__MarkHierarchyDirty(bone->child);
    }
}

extern "C" {

// Rotation from the space of the parent to that of the bone in the bind pose.
void Bone__GetBindRotationFromParent(Bone* bone, Mat33* out) {
    if (bone->parent) {
        Mat33 own(bone->def->inverseBind);
        Mat33 parent(bone->parent->def->inverseBind);
        Transpose(parent);
        *out = parent * own;
    } else {
        out->SetIdentity();
    }
}

// Sets the rest pose of a bone to the rotation that an animation file gives for it.
void Bone__SetRestRotation(Bone* bone, Mat33* rotation) {
    Matrix__InvertAffine(&bone->def->inverseBind, &bone->bind);
    Mat33 toBone;
    Bone__GetBindRotationFromParent(bone, &toBone);
    Mat33 turn;
    Mtx44 m;
    turn = *rotation * toBone;
    m.Set(turn);
    bone->bind.Mul(m, bone->bind);
}

// The local transform that gives a bone the sampled position, scale and rotation.
void Bone__ComputeLocalFromSample(Bone* bone, Mtx44* out, AnimSample sample) {
    Mtx44 pose;
    Mtx44 inModel;
    Quat__ToMatrix((Quat*)sample.rot, &pose);
    pose.PreScale(sample.scale);
    pose.SetPos(sample.pos);
    inModel.Mul(pose, bone->bind);
    out->Mul(bone->def->inverseBind, inModel);
}

// The local transform of a bone at a time of a track. Returns whether the track has a position.
int Bone__SampleTrack(AnimationTrack* track, Bone* bone, Mtx44* out, int time, int mirrored, Vec3f* scale) {
    AnimSample sample;
    int moves = AnimationTrack__Sample(&sample, track, time, mirrored);
    if (bone->b.moveScale != 0 && sample.pos.Y() != 0.0f) sample.pos *= (float)bone->b.moveScale * (1.0f / 128.0f);
    if (scale) *scale = sample.scale;
    Bone__ComputeLocalFromSample(bone, out, sample);
    return moves;
}

// Puts a bone and all below it into the rest pose and updates the skeleton.
void Bone__ResetHierarchyAndUpdate(Bone* bone) {
    if (bone) {
        Bone__ResetHierarchy(bone);
        Bone__UpdateTransform(bone->skeleton);
    }
}

// Puts a bone, its siblings and all below them into the rest pose.
void Bone__ResetHierarchy(Bone* bone) {
    if (bone) {
        if (!(bone->flags & kBoneIdentity)) {
            bone->local.SetIdentity();
            bone->flags |= kBoneIdentity | kBoneDirty;
        }
    }
    if (bone->child) Bone__ResetHierarchy(bone->child);
    if (bone->next) Bone__ResetHierarchy(bone->next);
}

// To be called after a change of Bone::local.
void Bone__MarkTransformDirty(Bone* bone) {
    if (bone) {
        bone->flags &= ~kBoneIdentity;
        MarkDirty(bone);
        bone->skeleton->dirty = 1;
    }
    lbl_803D6B0C.bonesComputed++;
}

// Marks a bone, its siblings and all below them.
void Bone__MarkHierarchyDirty(Bone* bone) {
    MarkDirty(bone);
    if (bone->next) Bone__MarkHierarchyDirty(bone->next);
}

// The name is the wrong way round: the bone is shown when the argument is set. It then starts in the rest pose.
void Bone__SetVisible(Bone* bone, int visible) {
    if (!bone) return;
    int scale = 0;
    if (visible) scale = kBoneFullScale;
    if (bone->b.scale == scale) return;
    bone->b.scale = scale;
    if (scale == kBoneFullScale) Bone__ResetTransform(bone);
    MarkDirty(bone);
    bone->skeleton->dirty = 1;
}

// False for a bone that is hidden or scaled to nothing.
int Bone__IsRenderable(Bone* bone) {
    if (bone == 0) return 0;
    if (bone->b.scale == 0) return 0;
    if (__builtin_fabsf(bone->world.m[0][0]) < 1e-7f) return 0;
    if (__builtin_fabsf(bone->world.m[1][1]) < 1e-7f) return 0;
    return __builtin_fabsf(bone->world.m[2][2]) >= 1e-7f;
}

// Sets the size of a bone: 0 hides it, 1 is normal, the largest is almost 8.
void Bone__SetScale(Bone* bone, float size) {
    unsigned scale = (unsigned)(size * 32.0f);
    if (scale > 0xFF) scale = 0xFF;
    if (bone) {
        if (bone->b.scale != scale) {
            bone->b.scale = scale;
            MarkDirty(bone);
            bone->skeleton->dirty = 1;
        }
    }
}

// Applies the size of a bone to its world transform, about the start of the bone.
void Bone__ApplyScale(Bone* bone) {
    float scale = (float)(int)bone->b.scale * (1.0f / 32.0f);
    Mtx44 m;
    m.SetScale(scale, scale, scale);
    Vec3f pos;
    pos = bone->def->bind.Pos();
    pos -= pos * scale;
    m.SetPos(pos);
    bone->world.Mul(m, bone->world);
    bone->skeleton->dirty = 1;
}

// Sets the local transform (no result).
int Bone__SetTransformMatrix(Bone* bone, const Mtx44* m) {
    if (bone) {
        bone->local = *m;
        bone->flags &= ~kBoneIdentity;
        MarkDirty(bone);
        bone->skeleton->dirty = 1;
    }
}

// Puts a single bone into the rest pose.
void Bone__ResetTransform(Bone* bone) {
    if (!bone) return;
    if (bone->flags & kBoneIdentity) return;
    bone->local.SetIdentity();
    bone->flags |= kBoneIdentity;
    MarkDirty(bone);
    bone->skeleton->dirty = 1;
}

Mtx44* Bone__GetTransformMatrix(Bone* bone) {
    if (bone) return &bone->local;
    return 0;
}

Bone* Skeleton__GetBoneById(Skeleton* skeleton, int id) {
    if (skeleton == 0) return 0;
    if ((unsigned)id < skeleton->boneCount) return skeleton->bones + id;
    return 0;
}

// Computes the world transforms of all bones that are out of date.
void Bone__UpdateTransform(Skeleton* skeleton) {
    Bone* root = skeleton->bones;
    if (root->flags & kBoneDirty) {
        root->world = root->local;
        if (root->b.scale != kBoneFullScale) Bone__ApplyScale(root);
        root->flags &= ~kBoneDirty;
    }
    if (root->child) Bone__UpdateHierarchy(root->child);
    skeleton->dirty = 0;
}

// The same for a bone below the root, its siblings and all below them.
void Bone__UpdateHierarchy(Bone* bone) {
    if (bone->def->followBone[0]) Bone__UpdateFollow(bone);
    if (bone->flags & kBoneDirty) {
        bone->world.Mul(bone->local, bone->parent->world);
        if (bone->b.scale != kBoneFullScale) Bone__ApplyScale(bone);
        bone->flags &= ~kBoneDirty;
        lbl_803D6B0C.bonesUpdated++;
    }
    if (bone->child) Bone__UpdateHierarchy(bone->child);
    if (bone->next) Bone__UpdateHierarchy(bone->next);
}

// Turns a bone by a part of the rotation of one or two others, about its own start. With followEuler each axis has
// its own percentage; otherwise the first two are for the two bones, and the third, used alone, is for the x axis.
void Bone__UpdateFollow(Bone* bone) {
    BoneDef* def = bone->def;
    Quat none;
    Quat source;
    Quat turn;
    Mtx44 toStart;
    Mtx44 m;
    Quat__FromMatrix(Bone__GetTransformMatrix(Skeleton__GetBoneById(bone->skeleton, def->followBone[0])), &source);
    if (def->followEuler) {
        float px = (float)(int)def->followPercent[0];
        float py = (float)(int)def->followPercent[1];
        float pz = (float)(int)def->followPercent[2];
        float x = source.x * 0.01f, y = source.y * 0.01f, z = source.z * 0.01f;
        turn.x = px * x;
        turn.y = py * y;
        turn.z = pz * z;
        turn.w = 1.0f;
    } else if (def->followPercent[0]) {
        Quat__SetIdentity(&none);
        Quat__SlerpShortest(&none, &source, (float)(int)def->followPercent[0] * 0.01f, &turn);
        if (def->followPercent[1] && def->followBone[1]) {
            Quat first = turn;
            Quat second;
            Quat__FromMatrix(Bone__GetTransformMatrix(Skeleton__GetBoneById(bone->skeleton, def->followBone[1])), &source);
            Quat__SetIdentity(&none);
            Quat__SlerpShortest(&none, &source, (float)(int)def->followPercent[1] * 0.01f, &second);
            Quat__Multiply(&first, &second, &turn);
        }
    } else if (def->followPercent[2]) {
        Quat__SetIdentity(&turn);
        float x = source.x * 0.01f;
        turn.x = (float)(int)def->followPercent[2] * x;
    }
    Quat__ToMatrix(&turn, &m);
    const Vec3f& start = def->start;
    toStart.SetTranslate(start.x, start.y, start.z);
    m.Mul(m, toStart);
    m.PreTranslate(-start);
    Bone__SetTransformMatrix(bone, &m);
}

// The world transform of a bone, brought up to date together with its parents.
Mtx44* Bone__GetWorldMatrix(Bone* bone) {
    if (bone->flags & kBoneDirty) {
        if (bone->parent) {
            Bone__GetWorldMatrix(bone->parent);
            bone->world.Mul(bone->local, bone->parent->world);
        } else {
            bone->world = bone->local;
        }
        if (bone->b.scale != kBoneFullScale) Bone__ApplyScale(bone);
        bone->flags &= ~kBoneDirty;
        lbl_803D6B0C.bonesUpdated++;
    }
    return &bone->world;
}

// The place of a bone in the space of its parent, or of the model for the root.
void Bone__GetParentSpaceMatrix(Bone* bone, Mtx44* out) {
    out->Mul(bone->def->bind, bone->local);
    if (bone->parent) out->MulInverse(*out, bone->parent->def->bind);
}

// The same in the bind pose.
void Bone__GetBindParentSpaceMatrix(Bone* bone, Mtx44* out) {
    if (bone->parent) {
        *out = bone->def->bind.RelativeTo(bone->parent->def->bind);
    } else {
        *out = bone->def->bind;
    }
}

// Moves a bone to a place in the space of its parent: the reverse of Bone__GetParentSpaceMatrix.
void Bone__SetParentSpaceMatrix(Bone* bone, const Mtx44* place) {
    if (!bone) return;
    bone->local = bone->def->bind.InverseMul(*place);
    if (bone->parent) bone->local.Mul(bone->local, bone->parent->def->bind);
    Bone__MarkTransformDirty(bone);
}

BoneDef* Bone__GetDef(Bone* bone) { return bone->def; }

int Skeleton__FindBoneByName(Skeleton* skeleton, Bone** out, const char* name) {
    if (skeleton) {
        int i = 0;
        for (*out = skeleton->bones; i < skeleton->boneCount; (*out)++, i++) {
            if (strncasecmp(name, (*out)->def->name, 16) == 0) return 1;
        }
    }
    *out = 0;
    return 0;
}

// The number of the first bone whose name begins with the text; 0xFF and result 0 if there is none.
int Skeleton__FindBoneIdByName(Skeleton* skeleton, U8* id, const char* name) {
    BoneDef* def = skeleton->defs;
    for (int i = 0; i < skeleton->boneCount; i++, def++) {
        const char* boneName = def->name;
        unsigned length = strlen(name);
        unsigned compared = 16;
        if (length < compared) compared = length;
        if (strncasecmp(name, boneName, compared) == 0) {
            *id = def->id;
            return 1;
        }
    }
    *id = 0xFF;
    return 0;
}

int Skeleton__GetBoneWorldMatrix(Skeleton* skeleton, int id, Mtx44* out) {
    Bone* bone = Skeleton__GetBoneById(skeleton, id);
    if (bone) *out = *Bone__GetWorldMatrix(bone);
}

// The whole world transform of the parent, or of the bone itself if it is the root.
int Skeleton__GetBoneWorldRotation(Skeleton* skeleton, int id, Mtx44* out) {
    Bone* bone = Skeleton__GetBoneById(skeleton, id);
    if (bone) {
        Bone* parent = bone->parent;
        if (!parent) parent = bone;
        *out = *Bone__GetWorldMatrix(parent);
    }
}

// The place of a bone in model space.
int Skeleton__GetBoneModelMatrix(Skeleton* skeleton, int id, Mtx44* out) {
    Bone* bone = Skeleton__GetBoneById(skeleton, id);
    if (bone) out->Mul(bone->def->bind, *Bone__GetWorldMatrix(bone));
}

// The end of a bone in model space.
void Skeleton__GetBoneModelOffsetPosition(Skeleton* skeleton, int id, Vec3f* out) {
    Bone* bone = Skeleton__GetBoneById(skeleton, id);
    if (bone) {
        Mtx44* world = Bone__GetWorldMatrix(bone);
        *out = world->TransformOnce(bone->def->end);
    }
}

// The start of a bone in model space.
int Skeleton__GetBoneModelPosition(Skeleton* skeleton, int id, Vec3f* out) {
    Bone* bone = Skeleton__GetBoneById(skeleton, id);
    if (bone) {
        Mtx44* world = Bone__GetWorldMatrix(bone);
        *out = world->TransformOnce(bone->def->start);
    }
}

// The end of a bone in the bind pose, in model space.
void Bone__GetBindEnd(Bone* bone, Vec3f* out) {
    if (!bone) return;
    *out = bone->def->end;
}

// The start of a bone in the bind pose, in model space.
void Bone__GetBindStart(Bone* bone, Vec3f* out) {
    if (!bone) return;
    *out = bone->def->start;
}

// The place of a bone in model space.
int Bone__GetModelMatrix(Bone* bone, Mtx44* out) { out->Mul(bone->def->bind, *Bone__GetWorldMatrix(bone)); }

// Sets whether a bone keeps its last pose instead of blending back to the rest pose.
int Bone__SetNoRest(Bone* bone, int on) {
    if (bone) {
        ((BoneFlagBits*)&bone->flags)->noRest = on;
        return 1;
    }
    return 0;
}

}
