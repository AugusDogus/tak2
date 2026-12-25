// Oriented boxes: setting one up, drawing it, and the test of two of them with its contact point and normal.
#include "game/functions.h"
#include "game/box.h"
#include "game/collision.h"
#include "game/pair_tests.h"

extern "C" {
const U8 kCorner0 = 0x01;
const U8 kCorner1 = 0x02;
const U8 kCorner2 = 0x04;
const U8 kCorner3 = 0x08;
const U8 kCorner4 = 0x10;
const U8 kCorner5 = 0x20;

extern const U32 kObbObbTested, kObbObbBit2, kObbObbNormal;
const U32 kObbObbSpheres = ObbObbPair::kDoneSpheres;
const U32 kObbObbTested = ObbObbPair::kDoneBoxes;
const U32 kObbObbBit2 = 0x04;
const U32 kObbObbRelative = ObbObbPair::kDoneRelative;
const U32 kObbObbPoints = ObbObbPair::kDonePoints;
const U32 kObbObbAxis = ObbObbPair::kDoneAxis;
const U32 kObbObbNormal = ObbObbPair::kDoneNormal;
}

BoxCorner kBoxCorners[8] = {
    { 0, 1, 2 }, { 3, 1, 2 }, { 0, 1, 5 }, { 3, 1, 5 }, { 0, 4, 2 }, { 3, 4, 2 }, { 0, 4, 5 }, { 3, 4, 5 },
};
BoxEdge kBoxEdges[12] = {
    { 0, 1 }, { 1, 3 }, { 3, 2 }, { 2, 0 }, { 5, 4 }, { 4, 6 }, { 6, 7 }, { 7, 5 }, { 0, 4 }, { 1, 5 }, { 2, 6 }, { 3, 7 },
};
// The corners of the six sides, no code uses them.
S32 kBoxSides[6][4] = {
    { 0, 2, 6, 4 }, { 1, 5, 7, 3 }, { 0, 1, 3, 2 }, { 4, 6, 7, 5 }, { 0, 4, 5, 1 }, { 2, 3, 7, 6 },
};

static inline F32* Floats(Vec3f& v) { return (F32*)&v; }
static inline Vec3f Corner(const F32* bounds, int i)
{
    Vec3f r;
    Floats(r)[0] = bounds[kBoxCorners[i].x];
    Floats(r)[1] = bounds[kBoxCorners[i].y];
    Floats(r)[2] = bounds[kBoxCorners[i].z];
    return r;
}
static inline void GetCorners(const ObbShape* box, Vec3f* out)
{
    const Mtx33& rot = *box->rot;
    const Vec3f& pos = *box->pos;
    const F32* bounds = (const F32*)&box->box;
    for (unsigned i = 0; i < 8; i++) out[i] = Corner(bounds, i) * rot + pos;
}

// ClipAxis for the z axis, where the half length has to be read inside the test.
static inline bool ClipAxisZ(float d, float s, const Vec3f& half, S32& face0, F32& t0, S32& face1, F32& t1)
{
    float h;
    if (!IsZero(d, Abs(s) + (h = half.z))) {
        float lo = (s - h) / d;
        float hi = (s + h) / d;
        if (lo <= hi) {
            if (lo > t1 || hi < t0) return false;
            if (lo > t0) { face0 = 4; t0 = lo; }
            if (hi < t1) { face1 = 5; t1 = hi; }
        } else {
            if (hi > t1 || lo < t0) return false;
            if (hi > t0) { face0 = 5; t0 = hi; }
            if (lo < t1) { face1 = 4; t1 = lo; }
        }
    } else {
        if (Abs(s) > h) return false;
    }
    return true;
}
// ClipLine with it, on the whole line.
static inline bool ClipToBox(const Aabb& box, const Vec3f& start, const Vec3f& dir, S32& face0, F32& t0, S32& face1, F32& t1)
{
    t0 = -kFarT;
    t1 = kFarT;
    if (ClipAxis(dir.x, -start.x, box.Hi().x, 0, face0, t0, face1, t1) &&
        ClipAxis(dir.y, -start.y, box.Hi().y, 1, face0, t0, face1, t1) &&
        ClipAxisZ(dir.z, -start.z, box.Hi(), face0, t0, face1, t1)) return true;
    return false;
}

// Share of the radius of a in the sum of both radii.
static inline float RadiusShare(const ObbObbPair* pair)
{
    float t = pair->a->radius + pair->b->radius;
    if (!IsZero(t, pair->a->radius)) t = pair->a->radius / t;
    else t = 0.5f;
    return t;
}
static inline int Has(U32 v, U32 bit) { int r = 1; if (!(v & bit)) r = 0; return r; }

extern "C" {
// Sets the bounds and the radius; the frame stays as it is. box may be 0.
ObbShape* OrientedBox__InitFromCenterExtents(ObbShape* self, const Aabb* box)
{
    Aabb& bounds = self->box;
    self->type = kShapeObb;
    if (box) {
        bounds.lo = box->lo;
        bounds.hi = box->hi;
        self->radius = bounds.hi.Length();
        Vec3f unused0, unused1, unused2;       // the original reserves the space
    }
    return self;
}

// Constructor of ObbShape with a frame that belongs to someone else.
ObbShape* OrientedBox__Construct(ObbShape* self, Mtx33* rot, Vec3f* pos, const Aabb* box)
{
    OrientedBox__InitFromCenterExtents(self, box);
    self->rot = rot;
    self->pos = pos;
    return self;
}

// Draws the twelve edges.
void OrientedBox__DebugDraw(ObbShape* self, int color)
{
    Vec3f corners[8];
    GetCorners(self, corners);
    for (unsigned i = 0; i < 12; i++) DebugDraw__Line_801BDA74(corners[kBoxEdges[i].a], corners[kBoxEdges[i].b], color);
}

// Not in retail, see collision_mgr.cpp: a box around eight corners, with the middle of the corners as its centre.
void OrientedBox__Dropped1(ObbShape* self, const Vec3f* corners, Vec3f* axis)
{
    Vec3f sum(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 8; i++) sum += corners[i];
    *self->pos = sum * 0.125f;
    *axis = corners[1] - corners[0];
    *axis *= 1.0f / axis->Length();
}
// Not in retail, see collision_mgr.cpp: gives the box the axes of the world, or turns its first axis to the given direction.
int OrientedBox__Dropped2(ObbShape* self, const Vec3f* direction)
{
    Vec3f x(1.0f, 0.0f, 0.0f);
    Vec3f y(0.0f, 1.0f, 0.0f);
    int turned = 0;
    if (!(LenSq(*direction) < 1e-7f)) {
        x = Unit(*direction);
        y = Unit(Cross(Vec3f(x.y, x.z, x.x), x));
        turned = 1;
    }
    Vec3f z = Cross(x, y);
    F32* m = self->rot->m;
    m[0] = x.x; m[1] = x.y; m[2] = x.z;
    m[3] = y.x; m[4] = y.y; m[5] = y.z;
    m[6] = z.x; m[7] = z.y; m[8] = z.z;
    return turned;
}
// Not in retail, see collision_mgr.cpp: whether two boxes are about the same.
int OrientedBox__Dropped3(const ObbShape* a, const ObbShape* b)
{
    if (DistSq(*a->pos, *b->pos) > 0.0001f) return 0;
    float x = Dot(a->rot->Right(), b->rot->Right());
    float y = Dot(a->rot->Up(), b->rot->Up());
    float z = Dot(a->rot->Fwd(), b->rot->Fwd());
    if (x < 0.999f || y < 0.999f || z < 0.999f) return 0;
    return Abs(a->radius - b->radius) < 0.01f && x + y + z <= 3.0f;
}

// Tests the boxes once on their 15 separating axes: the axes of a, the axes of b and the cross products of both. Keeps the overlap on each
// axis and, if the boxes touch, the frame of a relative to b.
int ObbObbPair__Test(ObbObbPair* self)
{
    if (self->done & ObbObbPair::kDoneBoxes) return self->hit;
    self->hit = 0;
    self->done |= ObbObbPair::kDoneBoxes;
    const ObbShape* a = self->a;
    const ObbShape* b = self->b;
    Vec3f a0, a1, a2;
    a0 = a->rot->Right();
    a1 = a->rot->Up();
    a2 = a->rot->Fwd();
    Vec3f b0, b1, b2;
    b0 = b->rot->Right();
    b1 = b->rot->Up();
    b2 = b->rot->Fwd();
    Vec3f d = *a->pos - *b->pos;
    F32 R[3][3], Q[3][3], T[3];     // axes of a in the frame of b, their absolute values, d in the frame of a
    const Vec3f& A = a->Half();
    const Vec3f& B = b->Half();
    float ra, rb, t;
    R[0][0] = Dot(a0, b0);
    R[0][1] = Dot(a0, b1);
    R[0][2] = Dot(a0, b2);
    T[0] = Dot(a0, d);
    Q[0][0] = Abs(R[0][0]);
    Q[0][1] = Abs(R[0][1]);
    Q[0][2] = Abs(R[0][2]);
    t = Abs(T[0]);
    rb = B.x * Q[0][0] + B.y * Q[0][1] + B.z * Q[0][2];
    self->depth[0] = A.x + rb - t;
    if (self->depth[0] < 0.0f) return 0;
    R[1][0] = Dot(a1, b0);
    R[1][1] = Dot(a1, b1);
    R[1][2] = Dot(a1, b2);
    T[1] = Dot(a1, d);
    Q[1][0] = Abs(R[1][0]);
    Q[1][1] = Abs(R[1][1]);
    Q[1][2] = Abs(R[1][2]);
    t = Abs(T[1]);
    rb = B.x * Q[1][0] + B.y * Q[1][1] + B.z * Q[1][2];
    self->depth[1] = A.y + rb - t;
    if (self->depth[1] < 0.0f) return 0;
    R[2][0] = Dot(a2, b0);
    R[2][1] = Dot(a2, b1);
    R[2][2] = Dot(a2, b2);
    T[2] = Dot(a2, d);
    Q[2][0] = Abs(R[2][0]);
    Q[2][1] = Abs(R[2][1]);
    Q[2][2] = Abs(R[2][2]);
    t = Abs(T[2]);
    rb = B.x * Q[2][0] + B.y * Q[2][1] + B.z * Q[2][2];
    self->depth[2] = A.z + rb - t;
    if (self->depth[2] < 0.0f) return 0;
    t = Abs(Dot(b0, d));
    ra = A.x * Q[0][0] + A.y * Q[1][0] + A.z * Q[2][0];
    self->depth[3] = ra + B.x - t;
    if (self->depth[3] < 0.0f) return 0;
    t = Abs(Dot(b1, d));
    ra = A.x * Q[0][1] + A.y * Q[1][1] + A.z * Q[2][1];
    self->depth[4] = ra + B.y - t;
    if (self->depth[4] < 0.0f) return 0;
    t = Abs(Dot(b2, d));
    ra = A.x * Q[0][2] + A.y * Q[1][2] + A.z * Q[2][2];
    self->depth[5] = ra + B.z - t;
    if (self->depth[5] < 0.0f) return 0;
    t = Abs(T[2] * R[1][0] - T[1] * R[2][0]);
    ra = A.y * Q[2][0] + A.z * Q[1][0];
    rb = B.y * Q[0][2] + B.z * Q[0][1];
    self->depth[6] = ra + rb - t;
    if (self->depth[6] < 0.0f) return 0;
    t = Abs(T[2] * R[1][1] - T[1] * R[2][1]);
    ra = A.y * Q[2][1] + A.z * Q[1][1];
    rb = B.x * Q[0][2] + B.z * Q[0][0];
    self->depth[7] = ra + rb - t;
    if (self->depth[7] < 0.0f) return 0;
    t = Abs(T[2] * R[1][2] - T[1] * R[2][2]);
    ra = A.y * Q[2][2] + A.z * Q[1][2];
    rb = B.x * Q[0][1] + B.y * Q[0][0];
    self->depth[8] = ra + rb - t;
    if (self->depth[8] < 0.0f) return 0;
    t = Abs(T[0] * R[2][0] - T[2] * R[0][0]);
    ra = A.x * Q[2][0] + A.z * Q[0][0];
    rb = B.y * Q[1][2] + B.z * Q[1][1];
    self->depth[9] = ra + rb - t;
    if (self->depth[9] < 0.0f) return 0;
    t = Abs(T[0] * R[2][1] - T[2] * R[0][1]);
    ra = A.x * Q[2][1] + A.z * Q[0][1];
    rb = B.x * Q[1][2] + B.z * Q[1][0];
    self->depth[10] = ra + rb - t;
    if (self->depth[10] < 0.0f) return 0;
    t = Abs(T[0] * R[2][2] - T[2] * R[0][2]);
    ra = A.x * Q[2][2] + A.z * Q[0][2];
    rb = B.x * Q[1][1] + B.y * Q[1][0];
    self->depth[11] = ra + rb - t;
    if (self->depth[11] < 0.0f) return 0;
    t = Abs(T[1] * R[0][0] - T[0] * R[1][0]);
    ra = A.x * Q[1][0] + A.y * Q[0][0];
    rb = B.y * Q[2][2] + B.z * Q[2][1];
    self->depth[12] = ra + rb - t;
    if (self->depth[12] < 0.0f) return 0;
    t = Abs(T[1] * R[0][1] - T[0] * R[1][1]);
    ra = A.x * Q[1][1] + A.y * Q[0][1];
    rb = B.x * Q[2][2] + B.z * Q[2][0];
    self->depth[13] = ra + rb - t;
    if (self->depth[13] < 0.0f) return 0;
    t = Abs(T[1] * R[0][2] - T[0] * R[1][2]);
    ra = A.x * Q[1][2] + A.y * Q[0][2];
    rb = B.x * Q[2][1] + B.y * Q[2][0];
    self->depth[14] = ra + rb - t;
    if (self->depth[14] < 0.0f) return 0;
    self->hit = 1;
    self->relative.Set(*(const Mtx33*)(const void*)R);
    self->relative.SetPos(Dot(b0, d), Dot(b1, d), Dot(b2, d));
    self->done |= ObbObbPair::kDoneRelative;
    return 1;
}

// Not in retail, see collision_mgr.cpp: the distance of the centres as a direction, up if they are at one place.
void ObbObbPair__Dropped1(const ObbObbPair* self, Vec3f* direction)
{
    *direction = *self->a->pos - *self->b->pos;
    if (!Normalize(*direction)) direction->Set(0.0f, 1.0f, 0.0f);
}

// Clips the twelve edges of the box with the frame m and the half lengths half against the other box, in the frame of the latter.
void ObbObbPair__ClipBoxEdges(ObbObbPair* self, const Mtx44* m, const Vec3f* half, ObbShape* box, int tag)
{
    Vec3f x, y, z;
    x = m->Right();
    y = m->Up();
    z = m->Fwd();
    x *= half->x;
    y *= half->y;
    z *= half->z;
    Vec3f center;
    center = m->Pos();
    Vec3f t = center + y;
    ObbObbPair__ClipEdge(self, t + z, x, box, tag);
    ObbObbPair__ClipEdge(self, t - z, x, box, tag);
    t = center - y;
    ObbObbPair__ClipEdge(self, t + z, x, box, tag);
    ObbObbPair__ClipEdge(self, t - z, x, box, tag);
    t = center + x;
    ObbObbPair__ClipEdge(self, t + z, y, box, tag);
    ObbObbPair__ClipEdge(self, t - z, y, box, tag);
    ObbObbPair__ClipEdge(self, t + y, z, box, tag);
    ObbObbPair__ClipEdge(self, t - y, z, box, tag);
    t = center - x;
    ObbObbPair__ClipEdge(self, t + z, y, box, tag);
    ObbObbPair__ClipEdge(self, t - z, y, box, tag);
    ObbObbPair__ClipEdge(self, t + y, z, box, tag);
    ObbObbPair__ClipEdge(self, t - y, z, box, tag);
}

// Clips one edge (centre and half of its length as a vector, in the frame of box) against box. Its ends inside the edge become contact
// points in world space.
void ObbObbPair__ClipEdge(ObbObbPair* self, const Vec3f& center, const Vec3f& half, ObbShape* box, int tag)
{
    Vec3f start = center - half;
    Vec3f dir = half + half;
    S32 face0;
    F32 t0;
    S32 face1;
    F32 t1;
    if (ClipToBox(box->box, start, dir, face0, t0, face1, t1) && t0 <= 1.0f && t1 > 0.0f) {
        if (t0 >= 0.0f) {
            self->keys[self->count] = face0 | tag;
            self->points[self->count] = (start + dir * t0) * *box->rot + *box->pos;
            self->count++;
        }
        if (t1 < 1.0f) {
            self->keys[self->count] = face1 | tag;
            self->points[self->count] = (start + dir * t1) * *box->rot + *box->pos;
            self->count++;
        }
    }
}

// Sets pushAxis, not normalised: the sum of the normals of the faces that cut edges, pointing from b to a. Without contact points it is the
// distance of the centres.
void ObbObbPair__ComputePushAxis(ObbObbPair* self)
{
    if (self->count > 0) {
        Vec3f n[2];             // of the faces of a and of b
        ZeroVec(n[0]);
        ZeroVec(n[1]);
        Vec3f unused;           // the original clears a third vector
        ZeroVec(unused);
        for (int i = 0; i < self->count; i++) {
            unsigned key = self->keys[i];
            int side = Has(key, ObbObbPair::kFaceOfB);
            if ((key & 1) == 0) {
                switch ((key >> 1) & 3) {
                case 0: SetX(n[side], X(n[side]) - 1.0f); break;
                case 1: SetY(n[side], Y(n[side]) - 1.0f); break;
                case 2: SetZ(n[side], Z(n[side]) - 1.0f); break;
                }
            } else {
                switch ((key >> 1) & 3) {
                case 0: SetX(n[side], X(n[side]) + 1.0f); break;
                case 1: SetY(n[side], Y(n[side]) + 1.0f); break;
                case 2: SetZ(n[side], Z(n[side]) + 1.0f); break;
                }
            }
        }
        self->pushAxis = n[1] * *self->b->rot - n[0] * *self->a->rot;
    } else {
        self->pushAxis = *self->a->pos - *self->b->pos;
    }
    self->done |= ObbObbPair::kDoneAxis;
}

// Contact point and unit normal of the two boxes: centre and normal of a plane through the contact points. Computed once. Without an
// earlier test (ObbObbPair__Test) the relative frame gets only the rotation, as if both centres were at one place.
void ObbObbPair__GetContact(ObbObbPair* self, Vec3f* pos, Vec3f* normal)
{
    if (!(self->done & ObbObbPair::kDoneNormal)) {
        if (!(self->done & ObbObbPair::kDonePoints)) {
            self->count = 0;
            if (!HasRelative(self)) {
                SetRelative(self, self->a->rot->MulT(*self->b->rot));
                MarkRelative(self);
            }
            Mtx44 inverse;
            ObbObbPair__ClipBoxEdges(self, &self->relative, &self->a->box.hi, self->b, ObbObbPair::kFaceOfB);
            Matrix__InvertOrthonormal(&self->relative, &inverse);
            ObbObbPair__ClipBoxEdges(self, &inverse, &self->b->box.hi, self->a, 0);
            MarkPoints(self);
        }
        if (!(self->done & ObbObbPair::kDoneAxis)) ObbObbPair__ComputePushAxis(self);
        if (self->count > 0) {
            self->fit = Points__FitPlane(self->count, self->points, &self->pushAxis, &self->pos, &self->normal);
        } else {
            self->normal = self->pushAxis;
            if (!Normalize(self->normal)) self->normal.Set(0.0f, 1.0f, 0.0f);
            float t = RadiusShare(self);
            self->pos = *self->a->pos + self->pushAxis * t;
            self->fit = 0;
        }
        self->done |= ObbObbPair::kDoneNormal;
    }
    *pos = self->pos;
    *normal = self->normal;
}

// Not in retail, see collision_mgr.cpp: draws the contact points with the normal, up if it is not known yet.
void ObbObbPair__Dropped2(const ObbObbPair* self, int color)
{
    Vec3f normal(0.0f, 1.0f, 0.0f);
    if (self->done & ObbObbPair::kDoneNormal) normal = self->normal;
    for (int i = 0; i < self->count; i++) {
        DebugDraw__Point_801BDB48(self->points[i], color, 0.02f);
        DebugDraw__Vector(self->points[i], normal, color, 1.0f);
    }
}
}
