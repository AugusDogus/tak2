#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0
// ppcdiff-run: PPC_ARGS=a3=0
// ppcdiff-run: PPC_ARGS=a3=1
// ppcdiff-run: PPC_ARGS=a3=2
// ppcdiff-run: PPC_ARGS=a5=0
// ppcdiff-run: PPC_ARGS=a5=2
#include "math/vec.h"
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
// Normalises v; false (v unchanged) when it has no length.
static inline bool Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
static inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
struct M33 {
    F32 m[3][3];
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f;
    }
    void SetRow(int i, const Vec3f& v)
    {
        switch (i) {
        case 0:
        default: m[0][0] = v.x; m[0][1] = v.y; m[0][2] = v.z; break;
        case 1: m[1][0] = v.x; m[1][1] = v.y; m[1][2] = v.z; break;
        case 2: m[2][0] = v.x; m[2][1] = v.y; m[2][2] = v.z; break;
        }
    }
};
// Orthonormal frame from the unit vector d: row a is d, row b a vector perpendicular to d (built from the axis c, or from the
// smallest component of d when that degenerates), the remaining row completes it. Returns 0 and the identity when a and b are
// not two different row numbers.
extern "C" int fn_8020D3A0(M33* m, const Vec3f* d, int a, int b, int c)
{
    if (a < 0 || a > 2 || b < 0 || b > 2 || a == b) {
        m->SetIdentity();
        return 0;
    }
    Vec3f v;
    int ok;
    switch (c) {
    case 0: v.Set(0.0f, d->z, -d->y); ok = Normalize(v); break;
    case 1: v.Set(-d->z, 0.0f, d->x); ok = Normalize(v); break;
    case 2: v.Set(Y(*d), -X(*d), 0.0f); ok = Normalize(v); break;
    default: ok = 0; break;
    }
    if (!ok) {
        Vec3f t = Abs(*d);
        // number of the smallest component
        if (!(t.x >= t.y)) c = !(t.x >= t.z) ? 0 : 2;
        else c = !(t.y >= t.z) ? 1 : 2;
        switch (c) {
        case 0: v.Set(0.0f, d->z, -d->y); break;
        case 1: v.Set(-d->z, 0.0f, d->x); break;
        case 2: v.Set(Y(*d), -X(*d), 0.0f); break;
        }
        NormFast(v);
    }
    m->SetRow(a, *d);
    m->SetRow(b, Cross(v, *d));
    switch (a) {
    case 0:
        if (b == 1) m->SetRow(2, v);
        else m->SetRow(1, -v);
        break;
    case 1:
        if (b == 0) m->SetRow(2, -v);
        else m->SetRow(0, v);
        break;
    case 2:
        if (b == 0) m->SetRow(1, v);
        else m->SetRow(0, -v);
        break;
    }
    return 1;
}
