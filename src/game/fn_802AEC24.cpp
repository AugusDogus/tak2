#include "port/types.h"
struct M4;
extern "C" M4* Mtx44_Copy(M4*, const M4*);   // out-of-line copy of operator=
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
    // inverse(*this) * a for a rigid *this
    M4 InverseMul(const M4& a) const
    {
        PORT_TEMP0(M4, t);
        float a00 = a.m[0][0];
        float a01 = a.m[0][1];
        float a02 = a.m[0][2];
        float a10 = a.m[1][0];
        float a11 = a.m[1][1];
        float a12 = a.m[1][2];
        float a20 = a.m[2][0];
        float a21 = a.m[2][1];
        float a22 = a.m[2][2];
        t.m[0][0] = m[0][0] * a00 + m[1][0] * a10 + m[2][0] * a20;
        t.m[0][1] = m[0][0] * a01 + m[1][0] * a11 + m[2][0] * a21;
        t.m[0][2] = m[0][0] * a02 + m[1][0] * a12 + m[2][0] * a22;
        t.m[0][3] = 0.0f;
        t.m[1][0] = m[0][1] * a00 + m[1][1] * a10 + m[2][1] * a20;
        t.m[1][1] = m[0][1] * a01 + m[1][1] * a11 + m[2][1] * a21;
        t.m[1][2] = m[0][1] * a02 + m[1][1] * a12 + m[2][1] * a22;
        t.m[1][3] = 0.0f;
        t.m[2][0] = m[0][2] * a00 + m[1][2] * a10 + m[2][2] * a20;
        t.m[2][1] = m[0][2] * a01 + m[1][2] * a11 + m[2][2] * a21;
        t.m[2][2] = m[0][2] * a02 + m[1][2] * a12 + m[2][2] * a22;
        t.m[2][3] = 0.0f;
        float a30 = a.m[3][0];
        float a31 = a.m[3][1];
        float a32 = a.m[3][2];
        float d0 = m[3][0] * m[0][0] + m[3][1] * m[0][1] + m[3][2] * m[0][2];
        float d1 = m[3][0] * m[1][0] + m[3][1] * m[1][1] + m[3][2] * m[1][2];
        float d2 = m[3][0] * m[2][0] + m[3][1] * m[2][1] + m[3][2] * m[2][2];
        float x = a30, y = a31, z = a32;
        x -= d0 * a00;
        y -= d0 * a01;
        z -= d0 * a02;
        x -= d1 * a10;
        y -= d1 * a11;
        z -= d1 * a12;
        x -= d2 * a20;
        y -= d2 * a21;
        z -= d2 * a22;
        t.m[3][0] = x;
        t.m[3][1] = y;
        t.m[3][2] = z;
        t.m[3][3] = 1.0f;
        return t;
    }
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b01 = b.m[0][1];
        float b02 = b.m[0][2];
        float b10 = b.m[1][0];
        float b11 = b.m[1][1];
        float b12 = b.m[1][2];
        float b20 = b.m[2][0];
        float b21 = b.m[2][1];
        float b22 = b.m[2][2];
        float b30 = b.m[3][0];
        float b31 = b.m[3][1];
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
        Mtx44_Copy(this, &t);
    }
};
struct Info { char pad[0x40]; M4 local; char pad2[0xc0 - 0x80]; GP(Info) parent; char pad3[0xd8 - 0xc4]; GP(M4) world; };
extern "C" void Bone__MarkTransformDirty(Info*);
extern "C" void fn_802AEC24(Info* o, const M4* a)
{
    if (!o) return;
    o->local = o->world->InverseMul(*a);
    if (o->parent) o->local.Mul(o->local, *o->parent->world);
    Bone__MarkTransformDirty(o);
}
