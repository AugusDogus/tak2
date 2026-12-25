// ppcdiff-run: PPC_POKE=a1+0=0,0x803d5fb8=0,0x803d5fbc=0,0x803d5fc0=0,0x803d5fc4=0,0x803d5fc8=0,0x803d5fcc=0,0x803d5fd0=0,0x803d5fd4=0,0x803d5fd8=0,0x803d5fdc=0,0x803d5fe0=0,0x803d5fe4=0,0x803d5fe8=0,0x803d5fec=0,0x803d5ff0=0,0x803d5ff4=0,0x803d5fe8=0x0,a1+0x40=0,a1+0x44=0,a1+0x48=0
// ppcdiff-run: PPC_POKE=a1+0=0,0x803d5fb8=0,0x803d5fbc=0,0x803d5fc0=0,0x803d5fc4=0,0x803d5fc8=0,0x803d5fcc=0,0x803d5fd0=0,0x803d5fd4=0,0x803d5fd8=0,0x803d5fdc=0,0x803d5fe0=0,0x803d5fe4=0,0x803d5fe8=0,0x803d5fec=0,0x803d5ff0=0,0x803d5ff4=0,0x803d5fe8=0x3f800000,a1+0x40=0,a1+0x44=0,a1+0x48=0
// ppcdiff-run: PPC_POKE=a1+0=0,0x803d5fb8=0,0x803d5fbc=0,0x803d5fc0=0,0x803d5fc4=0,0x803d5fc8=0,0x803d5fcc=0,0x803d5fd0=0,0x803d5fd4=0,0x803d5fd8=0,0x803d5fdc=0,0x803d5fe0=0,0x803d5fe4=0,0x803d5fe8=0,0x803d5fec=0,0x803d5ff0=0,0x803d5ff4=0,0x803d5fe8=0xbf800000,a1+0x40=0,a1+0x44=0,a1+0x48=0
// ppcdiff-run: PPC_POKE=a1+0=0x10,a1+0x40=0x3f800000,a1+0x44=0x40000000,a1+0x48=0x40400000
// ppcdiff-run: PPC_POKE=a1+0=0x10,a1+0x40=0x3f800000,a1+0x44=0x40000000,a1+0x48=0x40400000,0x803d6028=0x3f800000,0x803d602c=0x40000000,0x803d6030=0x40400000
#include "math/vec.h"
struct M4;
extern "C" {
float fn_8018D424(float);          // sinf
float fn_8018D25C(float);          // cosf
float fn_8018C24C(float, float);   // atan2f
M4* fn_8000FBA0(M4*, const M4*);   // out-of-line copy of operator=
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
    void SetRotY(float a)
    {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRow(int i, const Vec3f& v) { m[i][0] = v.x; m[i][1] = v.y; m[i][2] = v.z; }
    Vec3f Row(int i) const { return Vec3f(m[i][0], m[i][1], m[i][2]); }
    void SetRot(const M4& o)
    {
        m[0][0] = o.m[0][0]; m[0][1] = o.m[0][1]; m[0][2] = o.m[0][2];
        m[1][0] = o.m[1][0]; m[1][1] = o.m[1][1]; m[1][2] = o.m[1][2];
        SetRow(2, o.Row(2));
    }
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
    void SetPos(const Vec3f& p) { m[3][0] = p.x; m[3][1] = p.y; m[3][2] = p.z; }
};
struct Inst {
    char pad0[2];
    U16 flags;
    char pad4[0xc];
    M4 mtx;                 // 0x10
};
extern "C" {
void fn_802760F4(Vec3f*, Vec3f*, Vec3f*, Vec3f*, M4*);   // matrix from three axes and a position
extern M4 lbl_803D6038;     // matrix the instance is drawn with
extern M4 lbl_803D5FF8;     // camera matrix
extern M4 lbl_803D5FB8;     // view matrix
extern F32 lbl_80406F68;    // pi
extern F32 lbl_80406064;
}
inline float X(const Vec3f& v) { return v.x; }
inline float Y(const Vec3f& v) { return v.y; }
inline float Z(const Vec3f& v) { return v.z; }
inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
inline Vec3f Transform(Vec3f& r, const Vec3f& v, const M4& M)
{
    r.Set(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + M.m[3][0],
          v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + M.m[3][1],
          v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + M.m[3][2]);
    return r;
}
inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
// Builds the matrix of an instance that turns to the camera: fully (flag 0x10) or about y only.
extern "C" void fn_80276178(Inst* o)
{
    Vec3f pos, v;
    if (o->flags & 0x10) {
        Vec3f a;
        lbl_803D6038 = o->mtx;
        Vec3f right = o->mtx.Pos();
        pos = right;
        Vec3f u, d;
        M4 out;
        Vec3f p = pos;
        Vec3f q = lbl_803D5FF8.Pos();
        Vec3f up(0.0f, 1.0f, 0.0f);
        d = p;
        d -= q;
        NormFast(d);
        d = Neg(d);
        u = up;
        u -= d * Dot(up, d);
        u.Normalize();
        right = Cross(u, d);
        fn_802760F4(&right, &u, &d, &p, &out);
        lbl_803D6038.SetRot(out);
    } else {
        pos = o->mtx.Pos();
        Transform(v, pos, lbl_803D5FB8);
        float yaw = lbl_80406064 + Atan2(-v.x, -v.z);
        lbl_803D6038.SetRotY(yaw);
        lbl_803D6038.Mul(o->mtx, lbl_803D6038);
        lbl_803D6038.SetPos(pos);
    }
}
