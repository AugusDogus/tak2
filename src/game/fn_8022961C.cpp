#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
// Oriented box pair (kind 3): depths, relative frame, contact keys and points.
struct Rot : Mtx33 {
    Vec3f Right() const { return Vec3f(m[0], m[1], m[2]); }
    Vec3f Up() const { return Vec3f(m[3], m[4], m[5]); }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float Abs(float x) { return __builtin_fabsf(x); }
struct Bounds {
    Vec3f pos, half;
    const Vec3f& Half() const { return half; }
};
struct Obb {
    S32 type;
    Bounds box;
    F32 radius;
    GP(Rot) rot;
    GP(Vec3f) pos;
};
struct M44 {
    F32 m[16];
    void Set(const F32* r)
    {
        m[0] = r[0]; m[1] = r[1]; m[2] = r[2]; m[3] = 0.0f;
        m[4] = r[3]; m[5] = r[4]; m[6] = r[5]; m[7] = 0.0f;
        m[8] = r[6]; m[9] = r[7]; m[10] = r[8]; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
    void SetPos(float x, float y, float z) { m[12] = x; m[13] = y; m[14] = z; }
};
struct BoxPair {
    S32 p0[6];
    GP(Obb) a;
    GP(Obb) b;
    U32 flags;
    S32 near, hit;
    F32 depth[15];
    Vec3f axis;
    M44 rel;            // axes of b in the frame of a
    S32 count;
    S32 keys[48];       // face (axis * 2 + side) | box tag
    Vec3f pts[48];
    Vec3f normal;
};
// Separating axis test of two oriented boxes (15 axes): keeps the overlap on every axis and the frame of b relative to a.
extern "C" int fn_8022961C(BoxPair* p)
{
    if (p->flags & 2) return p->hit;
    p->hit = 0;
    p->flags |= 2;
    const Obb* a = p->a;
    const Obb* b = p->b;
    Vec3f a0, a1, a2;
    a0 = a->rot->Right();
    a1 = a->rot->Up();
    a2 = a->rot->Fwd();
    Vec3f b0, b1, b2;
    b0 = b->rot->Right();
    b1 = b->rot->Up();
    b2 = b->rot->Fwd();
    Vec3f d = *a->pos - *b->pos;
    F32 R[3][3], Q[3][3], T[3];
    const Vec3f& A = a->box.Half();
    const Vec3f& B = b->box.Half();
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
    p->depth[0] = A.x + rb - t;
    if (p->depth[0] < 0.0f) return 0;
    R[1][0] = Dot(a1, b0);
    R[1][1] = Dot(a1, b1);
    R[1][2] = Dot(a1, b2);
    T[1] = Dot(a1, d);
    Q[1][0] = Abs(R[1][0]);
    Q[1][1] = Abs(R[1][1]);
    Q[1][2] = Abs(R[1][2]);
    t = Abs(T[1]);
    rb = B.x * Q[1][0] + B.y * Q[1][1] + B.z * Q[1][2];
    p->depth[1] = A.y + rb - t;
    if (p->depth[1] < 0.0f) return 0;
    R[2][0] = Dot(a2, b0);
    R[2][1] = Dot(a2, b1);
    R[2][2] = Dot(a2, b2);
    T[2] = Dot(a2, d);
    Q[2][0] = Abs(R[2][0]);
    Q[2][1] = Abs(R[2][1]);
    Q[2][2] = Abs(R[2][2]);
    t = Abs(T[2]);
    rb = B.x * Q[2][0] + B.y * Q[2][1] + B.z * Q[2][2];
    p->depth[2] = A.z + rb - t;
    if (p->depth[2] < 0.0f) return 0;
    t = Abs(Dot(b0, d));
    ra = A.x * Q[0][0] + A.y * Q[1][0] + A.z * Q[2][0];
    p->depth[3] = ra + B.x - t;
    if (p->depth[3] < 0.0f) return 0;
    t = Abs(Dot(b1, d));
    ra = A.x * Q[0][1] + A.y * Q[1][1] + A.z * Q[2][1];
    p->depth[4] = ra + B.y - t;
    if (p->depth[4] < 0.0f) return 0;
    t = Abs(Dot(b2, d));
    ra = A.x * Q[0][2] + A.y * Q[1][2] + A.z * Q[2][2];
    p->depth[5] = ra + B.z - t;
    if (p->depth[5] < 0.0f) return 0;
    t = Abs(T[2] * R[1][0] - T[1] * R[2][0]);
    ra = A.y * Q[2][0] + A.z * Q[1][0];
    rb = B.y * Q[0][2] + B.z * Q[0][1];
    p->depth[6] = ra + rb - t;
    if (p->depth[6] < 0.0f) return 0;
    t = Abs(T[2] * R[1][1] - T[1] * R[2][1]);
    ra = A.y * Q[2][1] + A.z * Q[1][1];
    rb = B.x * Q[0][2] + B.z * Q[0][0];
    p->depth[7] = ra + rb - t;
    if (p->depth[7] < 0.0f) return 0;
    t = Abs(T[2] * R[1][2] - T[1] * R[2][2]);
    ra = A.y * Q[2][2] + A.z * Q[1][2];
    rb = B.x * Q[0][1] + B.y * Q[0][0];
    p->depth[8] = ra + rb - t;
    if (p->depth[8] < 0.0f) return 0;
    t = Abs(T[0] * R[2][0] - T[2] * R[0][0]);
    ra = A.x * Q[2][0] + A.z * Q[0][0];
    rb = B.y * Q[1][2] + B.z * Q[1][1];
    p->depth[9] = ra + rb - t;
    if (p->depth[9] < 0.0f) return 0;
    t = Abs(T[0] * R[2][1] - T[2] * R[0][1]);
    ra = A.x * Q[2][1] + A.z * Q[0][1];
    rb = B.x * Q[1][2] + B.z * Q[1][0];
    p->depth[10] = ra + rb - t;
    if (p->depth[10] < 0.0f) return 0;
    t = Abs(T[0] * R[2][2] - T[2] * R[0][2]);
    ra = A.x * Q[2][2] + A.z * Q[0][2];
    rb = B.x * Q[1][1] + B.y * Q[1][0];
    p->depth[11] = ra + rb - t;
    if (p->depth[11] < 0.0f) return 0;
    t = Abs(T[1] * R[0][0] - T[0] * R[1][0]);
    ra = A.x * Q[1][0] + A.y * Q[0][0];
    rb = B.y * Q[2][2] + B.z * Q[2][1];
    p->depth[12] = ra + rb - t;
    if (p->depth[12] < 0.0f) return 0;
    t = Abs(T[1] * R[0][1] - T[0] * R[1][1]);
    ra = A.x * Q[1][1] + A.y * Q[0][1];
    rb = B.x * Q[2][2] + B.z * Q[2][0];
    p->depth[13] = ra + rb - t;
    if (p->depth[13] < 0.0f) return 0;
    t = Abs(T[1] * R[0][2] - T[0] * R[1][2]);
    ra = A.x * Q[1][2] + A.y * Q[0][2];
    rb = B.x * Q[2][1] + B.y * Q[2][0];
    p->depth[14] = ra + rb - t;
    if (p->depth[14] < 0.0f) return 0;
    p->hit = 1;
    p->rel.Set(R[0]);
    p->rel.SetPos(Dot(b0, d), Dot(b1, d), Dot(b2, d));
    p->flags |= 8;
    return 1;
}
