#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
struct M44 {
    F32 m[4][4];
};
struct M33 {
    F32 m[3][3];
    M33(const Vec3f& a, const Vec3f& b, const Vec3f& c)
    {
        m[0][0] = a.x; m[0][1] = a.y; m[0][2] = a.z;
        m[1][0] = b.x; m[1][1] = b.y; m[1][2] = b.z;
        m[2][0] = c.x; m[2][1] = c.y; m[2][2] = c.z;
    }
};
struct Def { char pad[0x54]; U32 flags; };
struct Eff {
    U32 id;
    U32 fl;
    S32 kind;
    GP(Def) def;
    Vec3f pos;
    Vec3f vel;
    char pad28[0x84 - 0x28];
    F32 radius;
    F32 f88;
    F32 angle;
};
extern "C" {
extern S32 lbl_80406020;
extern Vec3f lbl_803D5780;  // result
extern M44 lbl_803D5FF8;    // view matrix
float fn_8018D424(float);   // sinf
float fn_8018D25C(float);   // cosf
}
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f t;
    Vec3f& r = t;
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
    return t;
}
static inline Vec3f operator*(const Vec3f& v, const M33& M)
{
    return Vec3f(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0],
                 v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1],
                 v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2]);
}
static inline void Rotate(Vec3f& v, const M33& M) { v = (v * M).Ref(); }
static inline Vec3f MulBy(Vec3f& v, const M44& M)
{
    v.Set(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0],
          v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1],
          v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2]);
    return v;
}

// Point at distance radius from the effect position in the direction given by angle, interpreted by the mode in the
// top two bits of the definition's flags: 0 = in the view plane, 1 = on the ground plane, 2 = around the axis vel.
extern "C" Vec3f* fn_802926DC(Eff* e)
{
    if (lbl_80406020 == 0) lbl_80406020 = 1;
    float a = e->angle;
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    switch (e->def->flags & 0xc0000000u) {
    case 0x80000000u:
        if (X(e->vel) != 0.0f || Y(e->vel) != 0.0f || Z(e->vel) != 0.0f) {
            lbl_803D5780.Set(e->radius * s, 0.0f, e->radius * -c);
            Vec3f n = e->vel;
            NormFast(n);
            if (!(Y(n) >= -0.99f)) {
                lbl_803D5780.Set(e->radius * -s, 0.0f, e->radius * c);
            } else if (!(Y(n) >= 0.99f)) {
                Vec3f b, k;
                b = Vec3f(0.0f, 1.0f, 0.0f) - n * Y(n);
                NormFast(b);
                k = Cross(b, n);
                Rotate(lbl_803D5780, M33(b, n, k));
            }
            lbl_803D5780 += e->pos;
            break;
        }
    case 0:
        lbl_803D5780.Set(e->radius * c, e->radius * s, 0.0f);
        MulBy(lbl_803D5780, lbl_803D5FF8);
        lbl_803D5780 += e->pos;
        break;
    case 0x40000000u:
        lbl_803D5780.Set(e->radius * s + X(e->pos), Y(e->pos), e->radius * c + Z(e->pos));
        break;
    }
    return &lbl_803D5780;
}
