#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
// Clips [t0, t1] against one pair of box faces; f0 and f1 get the face numbers (axis * 2, + 1 for the positive side).
static inline bool Slab(float d, float s, float h, int axis, S32& f0, F32& t0, S32& f1, F32& t1)
{
    if (!IsZero(d, __builtin_fabsf(s) + h)) {
        float lo = (s - h) / d;
        float hi = (s + h) / d;
        if (!(lo > hi)) {
            if (lo > t1 || hi < t0) return false;
            if (!(lo <= t0)) { f0 = axis * 2; t0 = lo; }
            if (!(hi >= t1)) { f1 = axis * 2 + 1; t1 = hi; }
        } else {
            if (hi > t1 || lo < t0) return false;
            if (!(hi <= t0)) { f0 = axis * 2 + 1; t0 = hi; }
            if (!(lo >= t1)) { f1 = axis * 2; t1 = lo; }
        }
    } else {
        if (__builtin_fabsf(s) > h) return false;
    }
    return true;
}
// The same for the z pair, which reads the half length from the vector inside the test.
static inline bool SlabZ(float d, float s, const Vec3f& H, int axis, S32& f0, F32& t0, S32& f1, F32& t1)
{
    float h;
    if (!IsZero(d, __builtin_fabsf(s) + (h = H.z))) {
        float lo = (s - h) / d;
        float hi = (s + h) / d;
        if (!(lo > hi)) {
            if (lo > t1 || hi < t0) return false;
            if (!(lo <= t0)) { f0 = axis * 2; t0 = lo; }
            if (!(hi >= t1)) { f1 = axis * 2 + 1; t1 = hi; }
        } else {
            if (hi > t1 || lo < t0) return false;
            if (!(hi <= t0)) { f0 = axis * 2 + 1; t0 = hi; }
            if (!(lo >= t1)) { f1 = axis * 2; t1 = lo; }
        }
    } else {
        if (__builtin_fabsf(s) > h) return false;
    }
    return true;
}
struct Bounds {
    Vec3f pos, half;
    const Vec3f& Half() const { return half; }
    bool Clip(const Vec3f& o, const Vec3f& d, S32& f0, F32& t0, S32& f1, F32& t1) const
    {
        t0 = -3.39e38f;
        t1 = 3.39e38f;
        if (Slab(d.x, -o.x, Half().x, 0, f0, t0, f1, t1) &&
            Slab(d.y, -o.y, Half().y, 1, f0, t0, f1, t1) &&
            SlabZ(d.z, -o.z, Half(), 2, f0, t0, f1, t1)) return true;
        return false;
    }
};
struct Obb {
    S32 type;
    Bounds box;
    F32 radius;
    GP(Mtx33) rot;
    GP(Vec3f) pos;
};
struct M44 { F32 m[4][4]; };
struct Side { S32 face; F32 t; };
struct BoxPair {
    S32 p0[6];
    GP(Obb) a;
    GP(Obb) b;
    U32 flags;
    S32 near, hit;
    F32 depth[15];
    Vec3f axis;
    M44 rel;
    S32 count;
    S32 keys[48];
    Vec3f pts[48];
    Vec3f normal;
};
// Clips one edge of the other box (centre c, half length h) against box b and records its end points on the surface.
extern "C" void fn_8022A744(BoxPair* p, const Vec3f* c, const Vec3f* h, Obb* b, int tag)
{
    Vec3f start = *c - *h;
    Vec3f dir = *h + *h;
    S32 f0;
    F32 t0;
    S32 f1;
    F32 t1;
    if (b->box.Clip(start, dir, f0, t0, f1, t1) && !(t0 > 1.0f) && !(t1 <= 0.0f)) {
        if (!(t0 < 0.0f)) {
            p->keys[p->count] = f0 | tag;
            p->pts[p->count] = (start + dir * t0) * *b->rot + *b->pos;
            p->count++;
        }
        if (!(t1 >= 1.0f)) {
            p->keys[p->count] = f1 | tag;
            p->pts[p->count] = (start + dir * t1) * *b->rot + *b->pos;
            p->count++;
        }
    }
}
