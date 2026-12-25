// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x3f800000,0x92100004=0x00000000,0x92100008=0x3f000000,0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x3f800000,0x92000010=0x40000000,0x92000014=0x3e99999a,0x92000018=0x40000000,0x9200001c=0xbf800000,0x92000020=0x3f333333
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x3f800000,0x92100004=0x3f000000,0x92100008=0x00000000,0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x3f800000,0x92000010=0x40000000,0x92000014=0x3e99999a,0x92000018=0x40000000,0x9200001c=0xbf800000,0x92000020=0x3f333333
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x00000000,0x92100004=0x3f800000,0x92100008=0x00000000,0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x3f800000,0x92000010=0x00000000,0x92000014=0x3e4ccccd,0x92000018=0x40000000,0x9200001c=0x00000000,0x92000020=0x3ecccccd
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x00000000,0x92100004=0x3f800000,0x92100008=0x00000000,0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x3e4ccccd,0x92000010=0x00000000,0x92000014=0x3f800000,0x92000018=0x3ecccccd,0x9200001c=0x00000000,0x92000020=0x40000000
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x00000000,0x92100004=0x3f800000,0x92100008=0x00000000,0x92000000=0x3f800000,0x92000004=0x3f800000,0x92000008=0x3f800000,0x9200000c=0x3f800000,0x92000010=0x3f800000,0x92000014=0x3f800000,0x92000018=0x3f800000,0x9200001c=0x3f800000,0x92000020=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x00000000,0x92100004=0x00000000,0x92100008=0x00000000,0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x3f800000,0x92000010=0x40000000,0x92000014=0x3e99999a,0x92000018=0x40000000,0x9200001c=0xbf800000,0x92000020=0x3f333333
// ppcdiff-run: PPC_ARGS=a1=0,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x00000000,0x92100004=0x3f800000,0x92100008=0x00000000
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x00000000,0x92100004=0x3f800000,0x92100008=0x00000000,0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x3f000000,0x92000010=0x00000000,0x92000014=0x3f800000,0x92000018=0x3f800000,0x9200001c=0x00000000,0x92000020=0x40000000
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x00000000,0x92100004=0x00000000,0x92100008=0x3f800000,0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x3f800000,0x92000010=0x40000000,0x92000014=0x3e99999a,0x92000018=0x40000000,0x9200001c=0xbf800000,0x92000020=0x3f333333
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=0x92300000 PPC_POKE=0x92100000=0x00000000,0x92100004=0x3f800000,0x92100008=0x00000000,0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000,0x9200000c=0x3f000000,0x92000010=0x3f800000,0x92000014=0x3f800000,0x92000018=0x3f800000,0x9200001c=0x40000000,0x92000020=0x40000000
#include "port/types.h"
#include "math/vec.h"
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    SetCross(r, a, b);
    return r;
}
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
static inline Vec3f Unit(const Vec3f& v) { Vec3f d(v); Norm(Self(d)); return d; }
static inline void Flip(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
struct M33 : Mtx33 {
    void SetCol(int i, const Vec3f& v) { m[i] = v.x; m[i + 3] = v.y; m[i + 6] = v.z; }
};
// Matrix times column vector
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
// Fits a plane through n points by least squares: center = their mean, axis = the unit normal on the side of the direction up.
// Returns 0 (no points), 1 (all points at one place), 2 (points on one line) or 3 (fitted).
extern "C" int fn_801C877C(unsigned n, const Vec3f* pts, const Vec3f* up, Vec3f* center, Vec3f* axis)
{
    Vec3f U;
    float len = up->Length();
    if (IsZero(len, 1.0f)) U.Set(0.0f, 1.0f, 0.0f);
    else U = *up * (1.0f / len);
    Vec3f T;
    // Tangent: cross the normal with the axis it leans to least.
    int i0 = 0;
    float m = __builtin_fabsf(X(U));
    float ay = __builtin_fabsf(Y(U));
    if (!(ay >= m)) { m = ay; i0 = 1; }
    float az = __builtin_fabsf(Z(U));
    if (!(az >= m)) i0 = 2;
    switch (i0) {
    case 0: T.Set(0.0f, Z(U), -Y(U)); break;
    case 1: T.Set(-Z(U), 0.0f, X(U)); break;
    default: T.Set(Y(U), -X(U), 0.0f); break;
    }
    if (n == 0) {
        center->x = 0.0f; center->y = 0.0f; center->z = 0.0f;
        *axis = U;
        return 0;
    }
    Norm(T);
    M33 M;
    M.SetCol(0, T);
    M.SetCol(1, U);
    M.SetCol(2, Cross(T, U));
    center->x = 0.0f; center->y = 0.0f; center->z = 0.0f;
    unsigned i;
    for (i = 0; i < n; i++)
        *center += pts[i];
    *center *= 1.0f / (float)n;
    Vec3f q;
    float xx = 0.0f, xy = 0.0f, xz = 0.0f, yz = 0.0f, zz = 0.0f;
    for (i = 0; i < n; i++) {
        q = (pts[i] - *center) * M;
        xx += q.x * q.x;
        xy += q.x * q.y;
        xz += q.x * q.z;
        yz += q.y * q.z;
        zz += q.z * q.z;
    }
    if (!(xx >= 0.0001f) && !(zz >= 0.0001f)) {
        *axis = U;
        return 1;
    }
    axis->x = xz * yz - zz * xy;
    axis->y = xx * zz - xz * xz;
    axis->z = xz * xy - yz * xx;
    if (!(axis->y >= 0.0f)) Flip(*axis);
    float l = axis->Length();
    if (IsZero(l, 1.0f)) {
        if (xx > zz) {
            axis->x = -xx * xy;
            axis->y = xx * xx + xz * xz;
            axis->z = -xy * xz;
        } else {
            axis->x = -xz * yz;
            axis->y = zz * zz + xz * xz;
            axis->z = -yz * zz;
        }
        if (!(axis->y >= 0.0f)) Flip(*axis);
        *axis = MulCol(M, Unit(*axis));
        return 2;
    }
    *axis = MulCol(M, *axis * (1.0f / l));
    return 3;
}
