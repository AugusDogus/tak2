// BoneChain: a row of numbered bones that hangs from a skeleton. Binding it to the bones, reading its rest pose, posing the
// bones from the positions of the links, and searching for the nearest point.
#define OWNS_8023E73C
#include "game/functions.h"
#include "game/chain.h"
#include "game/model.h"
#include "game/variables.h"

// Bone::b.scale counts in 1/32.
static const float kBoneScaleUnit = 0.03125f;

extern "C" {
void BoneChain__ResetLinks(BoneChain* self);
void BoneChain__ApplyRootTransform(BoneChain* self);
int BoneChain__CheckParent(BoneChain* self, int i, Model* model, Vec3f* extent);
int BoneChain__GetRootFrame(BoneChain* self, F32* scale, Mtx44* unscaledBind, Mtx33* rot, Mtx44* inverse);
void BoneChain__GetLinkRotation(BoneChain* self, int i, const Mat33* frame, Mat33* out);
void BoneChain__MeasureBone(BoneChain* self, Model* model, BoneDef* bone, int withFollowers, Vec3f* extent);
void BoneChain__ClampJointAngles(BoneChain* self, BoneDef* bone, Vec3f* extent);
float BoneChain__FindNearestPoint(BoneChain* self, const Vec3f* point, Vec3f* nearest, S32* link, F32* fraction);

int DecomposeMatrix(const Mtx44* m, Mtx33* rot, Vec3f* pos, F32* scaleX, F32* scaleY, F32* scaleZ, F32* shearXY, F32* shearXZ,
                    F32* shearYZ) asm("Matrix__Decompose");
const Mtx44* Bone_World(Bone* bone) asm("Bone__GetWorldMatrix");
}

static inline Vec3f operator-=(Vec3f& v, float s) { v = v - s; return v; }
static inline Vec3f operator+=(Vec3f& v, float s) { v = v + s; return v; }
// BoneChain::Grow with the arguments of Min and Max exchanged, which decides the order of the compares.
static inline void GrowBox(BoneChain* self, const Vec3f& p)
{
    self->lo = Min(p, self->lo);
    self->hi = Max(p, self->hi);
}

// a * b for affine matrices, written out element by element.
static inline Mtx44 Product(const Mtx44& a, const Mtx44& b)
{
    PORT_TEMP0(Mtx44, t);
    t.m[0][0] = a.m[0][0] * b.m[0][0] + a.m[0][1] * b.m[1][0] + a.m[0][2] * b.m[2][0];
    t.m[0][1] = a.m[0][0] * b.m[0][1] + a.m[0][1] * b.m[1][1] + a.m[0][2] * b.m[2][1];
    t.m[0][2] = a.m[0][0] * b.m[0][2] + a.m[0][1] * b.m[1][2] + a.m[0][2] * b.m[2][2];
    t.m[0][3] = 0.0f;
    t.m[1][0] = a.m[1][0] * b.m[0][0] + a.m[1][1] * b.m[1][0] + a.m[1][2] * b.m[2][0];
    t.m[1][1] = a.m[1][0] * b.m[0][1] + a.m[1][1] * b.m[1][1] + a.m[1][2] * b.m[2][1];
    t.m[1][2] = a.m[1][0] * b.m[0][2] + a.m[1][1] * b.m[1][2] + a.m[1][2] * b.m[2][2];
    t.m[1][3] = 0.0f;
    t.m[2][0] = a.m[2][0] * b.m[0][0] + a.m[2][1] * b.m[1][0] + a.m[2][2] * b.m[2][0];
    t.m[2][1] = a.m[2][0] * b.m[0][1] + a.m[2][1] * b.m[1][1] + a.m[2][2] * b.m[2][1];
    t.m[2][2] = a.m[2][0] * b.m[0][2] + a.m[2][1] * b.m[1][2] + a.m[2][2] * b.m[2][2];
    t.m[2][3] = 0.0f;
    t.m[3][0] = a.m[3][0] * b.m[0][0] + a.m[3][1] * b.m[1][0] + a.m[3][2] * b.m[2][0] + b.m[3][0];
    t.m[3][1] = a.m[3][0] * b.m[0][1] + a.m[3][1] * b.m[1][1] + a.m[3][2] * b.m[2][1] + b.m[3][1];
    t.m[3][2] = a.m[3][0] * b.m[0][2] + a.m[3][1] * b.m[1][2] + a.m[3][2] * b.m[2][2] + b.m[3][2];
    t.m[3][3] = 1.0f;
    return t;
}
// transposed(a) * b
static inline Mat33 TransposeMul(const Mtx33& a, const Mtx33& b)
{
    Mat33 t(a.m[0] * b.m[0] + a.m[3] * b.m[3] + a.m[6] * b.m[6],
            a.m[0] * b.m[1] + a.m[3] * b.m[4] + a.m[6] * b.m[7],
            a.m[0] * b.m[2] + a.m[3] * b.m[5] + a.m[6] * b.m[8],
            a.m[1] * b.m[0] + a.m[4] * b.m[3] + a.m[7] * b.m[6],
            a.m[1] * b.m[1] + a.m[4] * b.m[4] + a.m[7] * b.m[7],
            a.m[1] * b.m[2] + a.m[4] * b.m[5] + a.m[7] * b.m[8],
            a.m[2] * b.m[0] + a.m[5] * b.m[3] + a.m[8] * b.m[6],
            a.m[2] * b.m[1] + a.m[5] * b.m[4] + a.m[8] * b.m[7],
            a.m[2] * b.m[2] + a.m[5] * b.m[5] + a.m[8] * b.m[8]);
    return t;
}

BoneChain::~BoneChain()
{
    if (links) delete[] links;
    if (name) delete[] name;
    if (child) delete child;
}

int BoneChain::ClearBones()
{
    if (name) delete[] name;
    if (links) delete[] links;
    name = 0;
    links = 0;
    count = 0;
    return 0;
}

// Keeps a copy of the name; 0 without memory.
extern "C" int BoneChain__SetName(BoneChain* self, const char* name)
{
    char* copy = new char[strlen(name) + 1];
    self->name = copy;
    int ok;
    if (copy) {
        strcpy(copy, name);
        ok = 1;
    } else {
        ok = 0;
    }
    return ok;
}

// n counts link 0 too, so it must be at least 2.
int BoneChain::AllocateBones(int n)
{
    if (n <= 1) return 0;
    count = n;
    ChainLink* p = new ChainLink[n];
    links = p;
    int ok = 0;
    if (p) ok = 1;
    return ok;
}

// Binds link i, from 1 on, to a bone and takes its rotation in the bind pose. Link 1 also sets link 0, the parent of its bone.
int BoneChain::SetBone(int i, Bone* bone)
{
    Mtx44 place;
    if (i <= 0 || i >= count) return 0;
    if (!bone) {
        char text[256];
        sprintf(text, "Cannot find bone %d (of %d) in chain %s\n", i, count - 1, (char*)name);
        CmdCon__PrintNotify(gConsole, text);
        return 0;
    }
    links[i].bone = bone;
    Bone__GetBindParentSpaceMatrix(bone, &place);
    links[i].rot.Set(place);
    if (i == 1) links[0].bone = links[1].bone->parent;
    return 1;
}

// Checks that the bones form a chain, measures them and takes the rest pose. 0 if a bone is not the child of the one before it.
int BoneChain::Attach(Instance* inst, const Mtx44* mtx)
{
    Model* model = inst->GetModel(0.0f);
    Vec3f extent;
    maxLinkLength = 0.0f;           // squared until the end of the loop
    for (int i = 1; i < count; i++) {
        if (!BoneChain__CheckParent(this, i, model, &extent)) return 0;
    }
    maxLinkLength = sqrtf(maxLinkLength);
    world = mtx;
    scale = 1.0f;
    Reset();
    return 1;
}

// 0 with a message if link i does not hang from the link before it. Otherwise raises maxLinkLength, which is squared here,
// to the size of its bone.
extern "C" int BoneChain__CheckParent(BoneChain* self, int i, Model* model, Vec3f* extent)
{
    Bone* bone = self->links[i].bone;
    if (bone->parent != self->links[i - 1].bone) {
        char text[256];
        sprintf(text, "Bone %d of chain %s is not the parent of bone %d.\n", i - 1, (char*)self->name, i);
        CmdCon__PrintNotify(gConsole, text);
        return 0;
    }
    BoneChain__MeasureBone(self, model, bone->def, 0, extent);
    float lengthSq = LenSq(*extent);
    if (lengthSq > self->maxLinkLength) self->maxLinkLength = lengthSq;
    return 1;
}

int BoneChain::HasName(const char* name)
{
    if (strcasecmp(this->name, name) == 0) return 1;
    if (child) {
        if (child->HasName(name)) return 1;
    }
    return 0;
}

// Makes other the first child if the first bones of both chains belong to the same bone group.
extern "C" int BoneChain__LinkIfSameRoot(BoneChain* self, BoneChain* other)
{
    if (self->links && other && other->links) {
        if (self->links[1].bone->def->group == other->links[1].bone->def->group) {
            other->child = self->child;
            self->child = other;
            return 1;
        }
    }
    return 0;
}

// Does nothing while the first bone is hidden.
void BoneChain::Reset()
{
    if (Bone__IsRenderable(links[1].bone)) {
        BoneChain__ResetLinks(this);
        BoneChain__ApplyRootTransform(this);
    }
}

// Puts the bones into the rest pose and takes the links and the box from them. The first bone also replaces the scale and
// the shear of its parent by one uniform scale.
extern "C" void BoneChain__ResetLinks(BoneChain* self)
{
    PORT_TEMP0(Mat33, rot);
    PORT_TEMP0(Mtx44, unscaledBind);
    PORT_TEMP0(Mtx44, inverse);
    if (!BoneChain__GetRootFrame(self, &self->scale, &unscaledBind, &rot, &inverse)) return;
    PORT_TEMP0(Mtx44, local);
    local.SetScale(self->scale, self->scale, self->scale);
    local.MulInverse(local, self->links[0].bone->def->bind);
    local.Mul(local, unscaledBind);
    Bone__SetTransformMatrix(self->links[1].bone, &local);
    PORT_TEMP0(Mtx44, place);
    place = *Bone_World(self->links[1].bone) * *self->world;
    self->scale *= kBoneScaleUnit * (float)self->links[1].bone->b.scale;
    self->links[0].pos = self->links[1].bone->def->start * place;
    self->lo = self->links[0].pos;
    self->hi = self->links[0].pos;
    self->links[1].pos = self->links[1].bone->def->end * place;
    GrowBox(self, self->links[1].pos);
    for (int i = 2; i < self->count; i++) {
        Bone__SetScale(self->links[i].bone, 1.0f);
        Bone__ResetTransform(self->links[i].bone);
        self->links[i].pos = self->links[i].bone->def->end * place;
        GrowBox(self, self->links[i].pos);
    }
}

// Widens the box by the size of the longest bone, then resets the next chain.
extern "C" void BoneChain__ApplyRootTransform(BoneChain* self)
{
    self->lo -= self->maxLinkLength * self->scale;
    self->hi += self->maxLinkLength * self->scale;
    if (self->child) self->child->Reset();
}

// Poses the bones so that they follow the positions of the links, then does the same for the next chain.
extern "C" void BoneChain__PoseBones(BoneChain* self)
{
    if (!Bone__IsRenderable(self->links[1].bone)) return;
    PORT_TEMP0(Mat33, frame);
    PORT_TEMP0(Mtx44, unscaledBind);
    PORT_TEMP0(Mtx44, inverse);
    if (!BoneChain__GetRootFrame(self, &self->scale, &unscaledBind, &frame, &inverse)) return;
    PORT_TEMP0(Mat33, rot);
    BoneChain__GetLinkRotation(self, 1, &frame, &rot);
    PORT_TEMP0(Mtx44, place);
    place.Set(rot * self->scale);
    place.SetPos(self->links[0].pos * inverse);
    place = self->links[1].bone->def->bind.InverseMul(place * unscaledBind);
    Bone__SetTransformMatrix(self->links[1].bone, &place);
    self->scale *= kBoneScaleUnit * (float)self->links[1].bone->b.scale;
    float inverseScale = 1.0f / self->scale;
    for (int i = 2; i < self->count; i++) {
        frame = rot * frame;
        BoneChain__GetLinkRotation(self, i, &frame, &rot);
        place.Set(rot);
        place.SetPos(MulRows((self->links[i - 1].pos - self->links[i - 2].pos) * inverseScale, frame));
        Bone__SetParentSpaceMatrix(self->links[i].bone, &place);
    }
    if (self->child) BoneChain__PoseBones(self->child);
}

// Splits the place of the bone of link 0 into its rotation and what is left: its bind matrix without the scale and the shear,
// the matrix from the world to its space, and the mean scale. 0 if a scale is 0.
extern "C" int BoneChain__GetRootFrame(BoneChain* self, F32* scale, Mtx44* unscaledBind, Mtx33* rot, Mtx44* inverse)
{
    PORT_TEMP0(Mtx44, place);
    PORT_TEMP0(Vec3f, pos);
    PORT_TEMP0(F32, scaleX); PORT_TEMP0(F32, scaleY); PORT_TEMP0(F32, scaleZ);
    PORT_TEMP0(F32, shearXY); PORT_TEMP0(F32, shearXZ); PORT_TEMP0(F32, shearYZ);
    Bone* bone = self->links[0].bone;
    place = Product(bone->def->bind, *Bone_World(bone)) * *self->world;
    DecomposeMatrix(&place, rot, &pos, &scaleX, &scaleY, &scaleZ, &shearXY, &shearXZ, &shearYZ);
    if (IsZero(scaleX, 1.0f) || IsZero(scaleY, 1.0f) || IsZero(scaleZ, 1.0f)) return 0;
    Mat33 unscale;
    float x = 1.0f / Abs(scaleX);
    float y = 1.0f / Abs(scaleY);
    float z = 1.0f / Abs(scaleZ);
    unscale.m[0] = x; unscale.m[1] = 0.0f; unscale.m[2] = 0.0f;
    unscale.m[3] = -shearXY * x; unscale.m[4] = y; unscale.m[5] = 0.0f;
    unscale.m[6] = (shearXY * shearYZ - shearXZ) * x; unscale.m[7] = -shearYZ * y; unscale.m[8] = z;
    unscaledBind->Set(unscale);
    unscaledBind->Mul(*unscaledBind, self->links[0].bone->def->bind);
    Mat33 toLocal;
    toLocal = TransposeMul(*rot, unscale);
    inverse->Set(toLocal);
    inverse->SetPos(-pos * toLocal);
    *scale = (Abs(scaleX) + Abs(scaleY) + Abs(scaleZ)) / 3.0f;
    return 1;
}

// Rotation of the bone of link i in the frame of the bone before it: its z axis is turned towards the link.
extern "C" void BoneChain__GetLinkRotation(BoneChain* self, int i, const Mat33* frame, Mat33* out)
{
    Mat33 toBone;
    toBone = self->links[i].rot * *frame;
    Mat33 turn;
    Vec3f x, y, z;
    z = toBone * (self->links[i].pos - self->links[i - 1].pos);
    if (!Normalize(z)) {
        z.Set(0.0f, 0.0f, 1.0f);
        y.Set(0.0f, 1.0f, 0.0f);
    } else if (z.x > 0.99999f) {
        z.Set(1.0f, 0.0f, 0.0f);
        y.Set(0.0f, 1.0f, 0.0f);
    } else if (z.x < -0.99999f) {
        z.Set(-1.0f, 0.0f, 0.0f);
        y.Set(0.0f, 1.0f, 0.0f);
    } else {
        y.Set(0.0f, z.z, -z.y);
        NormFast(y);
    }
    x = Cross(y, z);
    turn.SetRows(x, y, z);
    *out = turn * self->links[i].rot;
}

// The largest distances from the origin of a bone along its axes that its end and its box reach, at least 0.005. With
// withFollowers also those of the boxes of the bones that follow its rotation.
extern "C" void BoneChain__MeasureBone(BoneChain* self, Model* model, BoneDef* bone, int withFollowers, Vec3f* extent)
{
    *extent = bone->bind.ToLocal(bone->end);
    if (extent->x < 0.0f) extent->x = -extent->x;
    if (extent->y < 0.0f) extent->y = -extent->y;
    if (extent->z < 0.0f) extent->z = -extent->z;
    BoneChain__ClampJointAngles(self, bone, extent);
    if (withFollowers) {
        BoneDef* def = model->skeleton->defs;
        for (int i = 0; i < model->skeleton->boneCount; i++, def++) {
            if (def->followBone[0] == bone->id) BoneChain__ClampJointAngles(self, def, extent);
        }
    }
    if (extent->x < 0.005f) extent->x = 0.005f;
    if (extent->y < 0.005f) extent->y = 0.005f;
    if (extent->z < 0.005f) extent->z = 0.005f;
}

// Raises the extent to the box of the bone; it has nothing to do with angles.
extern "C" void BoneChain__ClampJointAngles(BoneChain* self, BoneDef* bone, Vec3f* extent)
{
    const Vec3f& hi = bone->box.hi;
    if (hi.x > extent->x) extent->x = hi.x;
    const Vec3f& lo = bone->box.lo;
    if (-lo.x > extent->x) extent->x = -lo.x;
    if (hi.y > extent->y) extent->y = hi.y;
    if (-lo.y > extent->y) extent->y = -lo.y;
    if (hi.z > extent->z) extent->z = hi.z;
    if (-lo.z > extent->z) extent->z = -lo.z;
}

// The z axis of the bone of link i in the world; (0, 0, 1) if there is no such link.
extern "C" void BoneChain__GetLinkDirection(BoneChain* self, int i, Vec3f* dir)
{
    if (i >= 0 && i < self->count) {
        PORT_TEMP0(Mtx44, place);
        Bone* bone = self->links[i].bone;
        place = Product(bone->def->bind, *Bone_World(bone)) * *self->world;
        *dir = place.Fwd();
        if (Normalize(*dir)) return;
    }
    dir->Set(0.0f, 0.0f, 1.0f);
}

// Debug display: the box of every bone at its link in changing colours, with withLinks also the links.
extern "C" void BoneChain__DebugDraw(BoneChain* self, int firstColor, int withLinks)
{
    for (int i = 1; i < self->count; firstColor++, i++) {
        int color = firstColor % 7;
        Bone* bone = self->links[i].bone;
        BoneDef* def = bone->def;
        PORT_TEMP(Mtx44, place)(Product(def->bind, *Bone_World(bone)) * *self->world);
        place.SetPos(self->links[i - 1].pos);
        DebugDraw__BoxTransformed(&def->box.lo, &def->box.hi, &place, color);
        if (withLinks) {
            DebugDraw__Line_801BDA74(&self->links[i - 1].pos, &self->links[i].pos, color);
            DebugDraw__Point_801BDB48(&self->links[i - 1].pos, color, 0.05f);
            DebugDraw__Point_801BDB48(&self->links[i].pos, color, 0.05f);
        }
    }
}

// The point of the chain that is nearest to a point; returns the squared distance. *link is the link at the end of the segment
// with that point, *fraction its place on the segment, 0 to 1.
extern "C" float BoneChain__FindNearestPoint(BoneChain* self, const Vec3f* point, Vec3f* nearest, S32* link, F32* fraction)
{
    *link = self->count - 1;
    *fraction = 1.0f;
    *nearest = self->links[*link].pos;
    float best = LenSq(*point - *nearest);
    for (int i = 1; i < self->count; i++) {
        int prev = i - 1;
        Vec3f toPoint = *point - self->links[prev].pos;
        Vec3f segment = self->links[i].pos - self->links[prev].pos;
        float along = Dot(toPoint, segment);
        if (along <= 0.0f) {
            if (*link != prev) {
                float distSq = LenSq(toPoint);
                if (distSq < best) {
                    *link = i;
                    *fraction = 0.0f;
                    *nearest = self->links[prev].pos;
                    best = distSq;
                }
            }
        } else {
            float lengthSq = LenSq(segment);
            if (along < lengthSq) {
                float t = along / lengthSq;
                float distSq = LenSq(toPoint) - t * along;
                if (distSq < best) {
                    *link = i;
                    *fraction = t;
                    *nearest = self->links[prev].pos + segment * t;
                    best = distSq;
                }
            }
        }
    }
    return best;
}

// The same search from the *link of the last one: it walks along the chain in both directions as long as that brings it
// nearer. Searches the whole chain if *link is out of range.
extern "C" float BoneChain__FindNearestPointFrom(BoneChain* self, const Vec3f* point, Vec3f* nearest, S32* link, F32* fraction)
{
    if (*link < 0 || *link >= self->count) return BoneChain__FindNearestPoint(self, point, nearest, link, fraction);
    int start = *link;
    if (start == 0) start = 1;
    int prev = start - 1;
    Vec3f toPoint = *point - self->links[prev].pos;
    Vec3f segment = self->links[start].pos - self->links[prev].pos;
    float best;
    float along = Dot(toPoint, segment);
    if (along <= 0.0f) {
        *fraction = 0.0f;
        best = LenSq(toPoint);
        *nearest = self->links[prev].pos;
    } else {
        *fraction = along / LenSq(segment);
        if (*fraction > 1.0f) *fraction = 1.0f;
        best = LenSq(toPoint) - *fraction * along;
        *nearest = self->links[prev].pos + segment * *fraction;
    }
    int i;
    for (i = start + 1; i < self->count; i++) {
        prev = i - 1;
        toPoint = *point - self->links[prev].pos;
        segment = self->links[i].pos - self->links[prev].pos;
        along = Dot(toPoint, segment);
        if (along <= 0.0f) break;
        float t = along / LenSq(segment);
        if (t > 1.0f) t = 1.0f;
        float distSq = LenSq(toPoint) - t * along;
        if (distSq >= best) break;
        *link = i;
        *fraction = t;
        *nearest = self->links[prev].pos + segment * t;
        best = distSq;
    }
    for (i = start - 1; i > 0; i--) {
        prev = i - 1;
        toPoint = *point - self->links[prev].pos;
        segment = self->links[i].pos - self->links[prev].pos;
        along = Dot(toPoint, segment);
        if (along <= 0.0f) {
            float distSq = LenSq(toPoint);
            if (distSq >= best) break;
            // The original does not set *link here.
            *fraction = 0.0f;
            *nearest = self->links[prev].pos;
            best = distSq;
        } else {
            float lengthSq = LenSq(segment);
            if (along > lengthSq) break;
            float t = along / lengthSq;
            float distSq = LenSq(toPoint) - t * along;
            if (distSq >= best) break;
            *link = i;
            *fraction = t;
            *nearest = self->links[prev].pos + segment * t;
            best = distSq;
        }
    }
    return best;
}
