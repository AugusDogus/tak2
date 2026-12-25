#include "port/types.h"
#include "math/vec.h"
struct M4;
extern "C" {
M4* fn_8000FBA0(M4*, const M4*);         // out-of-line copy of operator=
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
extern const F32 lbl_80406F88;           // degrees to radians
extern F32 lbl_803C6E88[][20];           // arc-length tables of the two curves
}
struct M4 {
    F32 m[4][4];
    M4() {}
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0];
        m[0][1] = o.m[0][1];
        m[0][2] = o.m[0][2];
        m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0];
        m[1][1] = o.m[1][1];
        m[1][2] = o.m[1][2];
        m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0];
        m[2][1] = o.m[2][1];
        m[2][2] = o.m[2][2];
        m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0];
        m[3][1] = o.m[3][1];
        m[3][2] = o.m[3][2];
        m[3][3] = o.m[3][3];
        return *this;
    }
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b10 = b.m[1][0];
        float b20 = b.m[2][0];
        float b30 = b.m[3][0];
        float b01 = b.m[0][1];
        float b11 = b.m[1][1];
        float b21 = b.m[2][1];
        float b31 = b.m[3][1];
        float b02 = b.m[0][2];
        float b12 = b.m[1][2];
        float b22 = b.m[2][2];
        float b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0];
        y = a.m[0][1];
        z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0];
        y = a.m[1][1];
        z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0];
        y = a.m[2][1];
        z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0];
        y = a.m[3][1];
        z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        fn_8000FBA0(this, &t);
    }
    void SetTranslate(float x, float y, float z)
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = x; m[3][1] = y; m[3][2] = z; m[3][3] = 1.0f;
    }
    M4& Ref() { return *this; }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // *this = *this * rotation about Z
    void RotateZ(float a)
    {
        PORT_TEMP0(M4, r);
        r.Ref().SetRotZ(a);
        Mul(*this, r);
    }
    // *this = *this * translate(v)
    void PostTranslate(const Vec3f& v)
    {
        PORT_TEMP0(M4, s);
        s.SetTranslate(v.x, v.y, v.z);
        Mul(*this, s);
    }
};
struct Roll { F32 a[2][2]; };          // roll angles, radians: by kind of bridge and side
extern Roll lbl_803BF73C;
extern S32 lbl_80405B90;               // lbl_803BF73C is set
struct Curve { Vec3f p[4]; };
// One end of a sprung bridge. Every F32 pair holds the values of the two sides.
struct Joint {
    Curve curve;
    F32 swingRest[2], twistRest[2];
    F32 swing[2], swingVel[2], twist[2], twistVel[2];
    F32 swingGoal[2], twistGoal[2];
    F32 oldSwing[2], oldSwingVel[2], oldTwist[2], oldTwistVel[2];
};
struct Config { char p0[0x488]; Vec3f rail[2][16]; };
struct Dangle {
    char p0[0x40c];
    F32 along;                 // 0..1: load position along the bridge
    char p410[0x440 - 0x410];
    S32 segments;
    F32 length;
    Joint joints[2];
    char p568[0x578 - 0x568];
    S32 kind;
    GP(Config) cfg;
    char p580[0x590 - 0x580];
    S32 rails;
    M4 mtx;                    // 594
    char p5d4[0x768 - 0x5d4];
    U32 flags;
    U32 Has(U32 f) const { return flags & f; }
};
extern "C" void fn_801C9980(Curve*, Vec3f* pos, Vec3f* dir, float t);
// Places the rider's matrix on the bridge: the point of the curve on the load's side at the travelled fraction plus
// the rail's offset there, rolled by a fixed angle and lifted a little.
extern "C" void fn_800A3A40(Dangle* p)
{
    int side = !p->Has(0x20000000);
    PORT_TEMP0(Vec3f, pos);
    int i;
    {
        int n = p->segments;
        float t = p->along;
        i = (int)(t * (float)n);
        if (i >= n)
            pos = p->joints[side].curve.p[3];
        else {
            float t0 = (float)i / (float)n;
            float t1 = (float)(i + 1) / (float)n;
            float u = (t - t0) / (t1 - t0);
            float a = lbl_803C6E88[side][i];
            float b = lbl_803C6E88[side][i + 1];
            fn_801C9980(&p->joints[side].curve, &pos, 0, u * (b - a) + a);
        }
    }
    {
        int n = p->rails;
        float t = p->along;
        i = (int)(t * (float)n);
        if (i >= n - 1)
            pos += p->cfg->rail[side][n - 1];
        else {
            Vec3f a = p->cfg->rail[side][i];
            Vec3f b = p->cfg->rail[side][i + 1];
            float t0 = (float)i / (float)n;
            float t1 = (float)(i + 1) / (float)n;
            float u = (t - t0) / (t1 - t0);
            pos += a + (b - a) * u;
        }
    }
    if (!lbl_80405B90) {
        F32 a[2][2] = { { lbl_80406F88 * 35.0f, lbl_80406F88 * -35.0f }, { lbl_80406F88 * 15.0f, lbl_80406F88 * -15.0f } };
        lbl_803BF73C = *(Roll*)a;
        lbl_80405B90 = 1;
    }
    p->mtx.SetTranslate(0.0f, -1.5f, 0.0f);
    p->mtx.RotateZ(lbl_803BF73C.a[p->kind][side]);
    p->mtx.PostTranslate(pos);
}
