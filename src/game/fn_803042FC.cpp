// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_802DCAB0=0x92610000 PPC_POKE=a1+0x4c=0x92600000,0x9261008c=0x92620000,0x9260015c=0x7f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_802DCAB0=0x92610000 PPC_POKE=a1+0x4c=0x92600000,0x9261008c=0x92620000,0x92600160=0xff800000,a1+0x78=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_802DCAB0=0x92610000 PPC_POKE=a1+0x4c=0x92600000,0x9261008c=0x92620000,0x92620040=0x7fc00000,0x92620048=0x7f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_802DCAB0=0x92610000 PPC_POKE=a1+0x4c=0x92600000,0x9261008c=0x92620000,a1+0x5c=0x7f800000,a1+0x64=0x7fc00000,0x9260015c=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_802DCAB0=0x92610000 PPC_POKE=a1+0x4c=0x92600000,0x9261008c=0x92620000,a1+0x68=0x7f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_802DCAB0=0x92610000 PPC_POKE=a1+0x4c=0x92600000,0x9261008c=0x92620000,0x92600178=0x7fc00000,a1+0x78=0x80000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x4c=0
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
struct M4;
struct View;
extern "C" {
M4* fn_8000FBA0(M4*, const M4*);             // out-of-line copy of operator=
float fn_8018D424(float);                    // sinf
float fn_8018D25C(float);                    // cosf
View* fn_802DCAB0(GP(char), int);            // view of a surface
extern GP(char) lbl_80405948;
extern const F32 lbl_80406F70;               // pi / 2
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
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetScale(float x, float y, float z)
    {
        m[0][0] = x; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = y; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = z; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotX(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // *this = *this * rotation about X
    void RotateX(float a)
    {
        PORT_TEMP0(M4, r);
        r.Ref().SetRotX(a);
        Mul(*this, r);
    }
    void PostTranslate(float x, float y, float z)
    {
        PORT_TEMP0(M4, s);
        s.SetTranslate(x, y, z);
        Mul(*this, s);
    }
    void PostScale(float x, float y, float z)
    {
        PORT_TEMP0(M4, s);
        s.SetScale(x, y, z);
        Mul(*this, s);
    }
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
    Vec3f Rotate(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2]);
    }
    // *this = *this * translate(v)
    void PostTranslate(const Vec3f& v)
    {
        PORT_TEMP0(M4, s);
        s.SetTranslate(v.x, v.y, v.z);
        Mul(*this, s);
    }
    void SetRotY(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // *this = *this * rotation about Y
    void RotateY(float a)
    {
        PORT_TEMP0(M4, r);
        r.Ref().SetRotY(a);
        Mul(*this, r);
    }
};
struct Camera { char p0[0x10]; M4 mtx; };
struct View { char p0[0x8c]; GP(Camera) camera; };
struct Owner { char p0[8]; S32 id; char pc[0x140]; F32 flowX, flowZ; char p154[8]; F32 scaleX, scaleZ; char p164[0x14]; F32 heading; };
struct Ripple {
    M4 mtx;
    U32 color;
    U16 id;
    F32 age;
    GP(Owner) owner;
    Vec3f pos;
    Vec3f offset;
    F32 angle, spin;
    F32 growEnd, shrinkStart;
    F32 size;
};
// Projected-texture matrix of a ripple: RotX(90) * T(0.5, 0, 0.5) * S(sx, 1, sz) * T(camera offset rotated by -heading)
// * S(1 / size) * RotY(angle) * T(offset) * RotX(-90).
extern "C" void fn_803042FC(Ripple* o)
{
    if (!o->owner) return;
    PORT_TEMP0(M4, m);
    m.SetIdentity();
    m.RotateX(lbl_80406F70);
    M4 r = fn_802DCAB0(lbl_80405948, o->owner->id)->camera->mtx;
    Vec3f eye = r.Pos();
    Vec3f d = eye - o->pos;
    r.SetIdentity();
    r.SetRotY(-o->owner->heading);
    d = r.Rotate(d);
    m.PostTranslate(0.5f, 0.0f, 0.5f);
    m.PostScale(o->owner->scaleX, 1.0f, o->owner->scaleZ);
    m.PostTranslate(d);
    float k = 1.0f / o->size;
    m.PostScale(k, k, k);
    m.RotateY(o->angle);
    m.PostTranslate(o->offset);
    m.RotateX(-lbl_80406F70);
    o->mtx = m;
}
