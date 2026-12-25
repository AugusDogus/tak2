#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_8018D424(float);                  // sinf
float fn_8018D25C(float);                  // cosf
extern F32 lbl_80406F88;             // degrees to radians
}
// M4 with SetRotX/Y/Z through SinCos(a, s, c), SetEuler (Y * (X * Z)), Mul, Transform, proved by fn_800FAB3C.
// Needs port/types.h, math/vec.h, fn_8018D424 (sinf), fn_8018D25C (cosf).
struct M4;
extern "C" int fn_8000FBA0(M4*, M4*);     // copy (out, in)
static inline void SinCos(float a, float& s, float& c)
{
    s = fn_8018D424(a);
    c = fn_8018D25C(a);
}
struct M4 {
    F32 m[4][4];
    M4() {}
    void SetRotX(float a)
    {
        float s, c;
        SinCos(a, s, c);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotZ(float a)
    {
        float s, c;
        SinCos(a, s, c);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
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
    void SetRotY(float a)
    {
        float s, c;
        SinCos(a, s, c);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // rotation by Euler angles: Y * (X * Z)
    void SetEuler(const Vec3f& a)
    {
        PORT_TEMP0(M4, tx);
        M4& x = tx;
        PORT_TEMP0(M4, y);
        PORT_TEMP0(M4, z);
        PORT_TEMP0(M4, t);
        x.SetRotX(a.x);
        y.SetRotY(a.y);
        z.SetRotZ(a.z);
        t.Mul(x, z);
        Mul(y, t);
    }
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
};
struct Camera {
    char p0[0x14];
    U32 flags;
    char p18[0x30 - 0x18];
    Vec3f pos;
    char p3c[0x64 - 0x3c];
    Vec3f offset;
    char p70[0xe0 - 0x70];
    F32 yaw;
    char pe4[0xfc - 0xe4];
    F32 dist;
};
extern "C" void fn_800FAB3C(Camera*, Vec3f*, float, Vec3f*);
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }

// Places the camera goal behind `target`: the offset (0, height, dist) is turned by the camera's yaw plus `yaw`
// (degrees); close up and without a scripted mode the height is fixed (flag 0x400000). Unless `raw`, fn_800FAB3C
// adjusts the goal and the camera's own offset is added.
extern "C" void fn_800F6C7C(Camera* c, float dist, float yaw, float height, Vec3f* target, Vec3f* out, float k, int raw)
{
    Vec3f v, ang, d;
    PORT_TEMP0(M4, m);
    float h;
    d = c->pos - *target;
    if (!(LenSq(d) >= c->dist * c->dist * 0.7f) && !(c->flags & 0x1180200)) {
        c->flags |= 0x400000;
        h = 0.8f;
    } else {
        c->flags &= ~0x400000;
        h = height;
    }
    Vec3f& off = c->offset;
    v.Set(0.0f, h, dist);
    ang.Set(0.0f, (yaw + c->yaw) * lbl_80406F88, 0.0f);
    m.SetEuler(ang);
    *out = m.Transform(v);
    *out += *target;
    float ty = target->y;
    if (raw) ty = ty + h + off.y; else ty = ty + h + off.y;
    out->y = ty;
    if (!raw) {
        fn_800FAB3C(c, target, k, out);
        out->x += c->offset.x;
        out->z += off.z;
    }
}
