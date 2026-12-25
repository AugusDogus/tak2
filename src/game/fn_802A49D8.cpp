#include "port/types.h"
#include "math/vec.h"
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline bool Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
static inline float X(const Vec3f& d) { return d.x; }
static inline float Z(const Vec3f& d) { return d.z; }
struct Rec {
    Vec3f p; Vec3f d; Vec3f n; F32 len; F32 t; char pad[0x30 - 0x2c];
};
// Direction from the ribbon's axis to the eye, worked out once per point.
extern "C" Vec3f fn_802A49D8(Rec* r, Vec3f* eye)
{
    if (X(r->n) != 3.39e38f) return Neg(r->n);
    Vec3f q = *eye - r->d * Dot(*eye - r->p, r->d);
    r->n = q - r->p;
    if (!Normalize(r->n)) {
        if (r->d.x == 0.0f && Z(r->d) == 0.0f) r->n.Set(1.0f, 0.0f, 0.0f);
        else r->n.Set(-Z(r->d), 0.0f, -X(r->d));
    }
    return r->n;
}
