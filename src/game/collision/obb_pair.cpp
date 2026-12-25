// Oriented boxes: setting one up, drawing it, and the test of two of them with its contact point and normal.
#define OWNS_80228C34
#include "game/functions.h"
#include "game/collision.h"

struct BoxCorner { S32 x, y, z; };      // indices into the six floats of an Aabb
struct BoxEdge { S32 a, b; };           // two corners

// Bits of ObbObbPair::done
enum {
    kDoneBoxes = 2,
    kDoneRelative = 8,
    kDonePoints = 0x10,
    kDoneAxis = 0x20,
    kDoneNormal = 0x40
};
// A contact key is axis * 2 + side of the face that cut the edge, with this bit when the face belongs to the box b.
enum { kFaceOfB = 8 };

extern "C" {
extern BoxCorner lbl_803A80A4[8];
extern BoxEdge lbl_803A8104[12];
extern S32 lbl_80407024;                // kDoneRelative
extern S32 lbl_80407028;                // kDonePoints
void ObbObbPair__ClipEdge(ObbObbPair* self, const Vec3f& center, const Vec3f& half, ObbShape* box, int tag);
}

static inline Mtx44& Relative(ObbObbPair* pair) { return *(Mtx44*)pair->relative; }
static inline void SetRot(F32* to, const F32* r)
{
    to[0] = r[0]; to[1] = r[1]; to[2] = r[2]; to[3] = 0.0f;
    to[4] = r[3]; to[5] = r[4]; to[6] = r[5]; to[7] = 0.0f;
    to[8] = r[6]; to[9] = r[7]; to[10] = r[8]; to[11] = 0.0f;
    to[12] = 0.0f; to[13] = 0.0f; to[14] = 0.0f; to[15] = 1.0f;
}
static inline void SetRelative(ObbObbPair* pair, Mat33 rows) { Relative(pair).Set(rows); }
static inline F32* Floats(Vec3f& v) { return (F32*)&v; }
static inline Vec3f Corner(const F32* bounds, int i)
{
    Vec3f r;
    Floats(r)[0] = bounds[lbl_803A80A4[i].x];
    Floats(r)[1] = bounds[lbl_803A80A4[i].y];
    Floats(r)[2] = bounds[lbl_803A80A4[i].z];
    return r;
}
static inline void GetCorners(const ObbShape* box, Vec3f* out)
{
    const Mtx33& rot = *box->rot;
    const Vec3f& pos = *box->pos;
    const F32* bounds = (const F32*)&box->box;
    for (unsigned i = 0; i < 8; i++) out[i] = Corner(bounds, i) * rot + pos;
}

// Clips the range t0 to t1 of a line against the two faces of one axis: d is the direction, s the negated start, h the half length.
// face0 and face1 get the faces that cut the range.
static inline bool ClipAxis(float d, float s, float h, int axis, S32& face0, F32& t0, S32& face1, F32& t1)
{
    if (!IsZero(d, Abs(s) + h)) {
        float lo = (s - h) / d;
        float hi = (s + h) / d;
        if (lo <= hi) {
            if (lo > t1 || hi < t0) return false;
            if (lo > t0) { face0 = axis * 2; t0 = lo; }
            if (hi < t1) { face1 = axis * 2 + 1; t1 = hi; }
        } else {
            if (hi > t1 || lo < t0) return false;
            if (hi > t0) { face0 = axis * 2 + 1; t0 = hi; }
            if (lo < t1) { face1 = axis * 2; t1 = lo; }
        }
    } else {
        if (Abs(s) > h) return false;
    }
    return true;
}
// The same for the z axis, where the half length has to be read inside the test.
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
static inline bool ClipLine(const Aabb& box, const Vec3f& start, const Vec3f& dir, S32& face0, F32& t0, S32& face1, F32& t1)
{
    t0 = -3.39e38f;
    t1 = 3.39e38f;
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
    for (unsigned i = 0; i < 12; i++) DebugDraw__Line_801BDA74(&corners[lbl_803A8104[i].a], &corners[lbl_803A8104[i].b], color);
}

// Tests the boxes once on their 15 separating axes: the axes of a, the axes of b and the cross products of both. Keeps the overlap on each
// axis and, if the boxes touch, the frame of a relative to b.
int ObbObbPair__Test(ObbObbPair* self)
{
    if (self->done & kDoneBoxes) return self->hit;
    self->hit = 0;
    self->done |= kDoneBoxes;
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
    SetRot(self->relative[0], R[0]);
    Relative(self).SetPos(Dot(b0, d), Dot(b1, d), Dot(b2, d));
    self->done |= kDoneRelative;
    return 1;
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
    if (ClipLine(box->box, start, dir, face0, t0, face1, t1) && t0 <= 1.0f && t1 > 0.0f) {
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
            int side = Has(key, kFaceOfB);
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
    self->done |= kDoneAxis;
}

// Contact point and unit normal of the two boxes: centre and normal of a plane through the contact points. Computed once. Without an
// earlier test (ObbObbPair__Test) the relative frame gets only the rotation, as if both centres were at one place.
void ObbObbPair__GetContact(ObbObbPair* self, Vec3f* pos, Vec3f* normal)
{
    if (!(self->done & kDoneNormal)) {
        if (!(self->done & kDonePoints)) {
            self->count = 0;
            if (!(self->done & lbl_80407024)) {
                SetRelative(self, self->a->rot->MulT(*self->b->rot));
                self->done |= lbl_80407024;
            }
            Mtx44 inverse;
            ObbObbPair__ClipBoxEdges(self, &Relative(self), &self->a->box.hi, self->b, kFaceOfB);
            Matrix__InvertOrthonormal(&Relative(self), &inverse);
            ObbObbPair__ClipBoxEdges(self, &inverse, &self->b->box.hi, self->a, 0);
            self->done |= lbl_80407028;
        }
        if (!(self->done & kDoneAxis)) ObbObbPair__ComputePushAxis(self);
        if (self->count > 0) {
            self->fit = Points__FitPlane(self->count, self->points, &self->pushAxis, &self->pos, &self->normal);
        } else {
            self->normal = self->pushAxis;
            if (!Normalize(self->normal)) self->normal.Set(0.0f, 1.0f, 0.0f);
            float t = RadiusShare(self);
            self->pos = *self->a->pos + self->pushAxis * t;
            self->fit = 0;
        }
        self->done |= kDoneNormal;
    }
    *pos = self->pos;
    *normal = self->normal;
}
}
