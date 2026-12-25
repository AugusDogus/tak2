#include "port/types.h"
struct M4;
extern "C" M4* fn_8000FBA0(M4*, const M4*);   // out-of-line copy of operator=
struct Vec3 {
    F32 x, y, z;
    Vec3() {}
    Vec3(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    Vec3 operator*(float s) const { return Vec3(x * s, y * s, z * s); }
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
};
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
    void SetScale(float x, float y, float z)
    {
        m[0][0] = x; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = y; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = z; m[2][3] = 0.0f;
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
    void MakeRelativeTo(const M4& p)
    {
        const M4& a = *this;
        PORT_TEMP0(M4, r);
        r.m[0][0] = a.m[0][0] * p.m[0][0] + a.m[0][1] * p.m[0][1] + a.m[0][2] * p.m[0][2];
        r.m[0][1] = a.m[0][0] * p.m[1][0] + a.m[0][1] * p.m[1][1] + a.m[0][2] * p.m[1][2];
        r.m[0][2] = a.m[0][0] * p.m[2][0] + a.m[0][1] * p.m[2][1] + a.m[0][2] * p.m[2][2];
        r.m[0][3] = 0.0f;
        r.m[1][0] = a.m[1][0] * p.m[0][0] + a.m[1][1] * p.m[0][1] + a.m[1][2] * p.m[0][2];
        r.m[1][1] = a.m[1][0] * p.m[1][0] + a.m[1][1] * p.m[1][1] + a.m[1][2] * p.m[1][2];
        r.m[1][2] = a.m[1][0] * p.m[2][0] + a.m[1][1] * p.m[2][1] + a.m[1][2] * p.m[2][2];
        r.m[1][3] = 0.0f;
        r.m[2][0] = a.m[2][0] * p.m[0][0] + a.m[2][1] * p.m[0][1] + a.m[2][2] * p.m[0][2];
        r.m[2][1] = a.m[2][0] * p.m[1][0] + a.m[2][1] * p.m[1][1] + a.m[2][2] * p.m[1][2];
        r.m[2][2] = a.m[2][0] * p.m[2][0] + a.m[2][1] * p.m[2][1] + a.m[2][2] * p.m[2][2];
        r.m[2][3] = 0.0f;
        float x = a.m[3][0] - p.m[3][0];
        float y = a.m[3][1] - p.m[3][1];
        float z = a.m[3][2] - p.m[3][2];
        r.m[3][0] = x * p.m[0][0] + y * p.m[0][1] + z * p.m[0][2];
        r.m[3][1] = x * p.m[1][0] + y * p.m[1][1] + z * p.m[1][2];
        r.m[3][2] = x * p.m[2][0] + y * p.m[2][1] + z * p.m[2][2];
        r.m[3][3] = 1.0f;
        *this = r;
    }
    // *this = scale(v) * *this
    void PreScale(const Vec3& v)
    {
        PORT_TEMP0(M4, s);
        s.SetScale(v.x, v.y, v.z);
        Mul(s, *this);
    }
    void SetPos(const Vec3& p)
    {
        m[3][0] = p.x;
        m[3][1] = p.y;
        m[3][2] = p.z;
    }
    void SetTranslate(float x, float y, float z)
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = x; m[3][1] = y; m[3][2] = z; m[3][3] = 1.0f;
    }
    // *this = translate(v) * *this
    void PreTranslate(const Vec3& v)
    {
        PORT_TEMP0(M4, s);
        s.SetTranslate(v.x, v.y, v.z);
        Mul(s, *this);
    }
    // *this = *this * translate(v)
    void PostTranslate(const Vec3& v)
    {
        PORT_TEMP0(M4, s);
        s.SetTranslate(v.x, v.y, v.z);
        Mul(*this, s);
    }
};
struct Node { M4 world; M4 local; char pad[0xc0 - 0x80]; GP(Node) parent; char pad2[4]; GP(Node) child; GP(Node) next; GP(char) skel; char pad3[4]; GP(M4) info; U32 flags; };
struct Stats { char pad[0x80]; S32 updates; };
extern "C" void fn_802AE4D8(Node* o, M4* out)
{
    out->Mul(*o->info, o->local);
    if (o->parent) out->MakeRelativeTo(*o->parent->info);
}
