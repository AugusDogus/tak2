#include "port/types.h"
extern "C" float fn_8018CF54(float x);   // sqrtf
// True if f is zero/denormal, or negligible relative to ref (compares float exponents).
static inline bool IsZero(float f, float ref) {
    unsigned e = (*(unsigned*)&f >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&ref >> 23) & 0xff) >= e + 127;
    return true;
}
struct Mtx33 { F32 m[9]; };
// math/vec.h's Vec3f, except that + and - read the components through value getters. With plain members the
// addresses of the gravity and the wind stay in the loop body.
struct Vec3f {
    F32 x, y, z;
    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    float X() const { return x; }
    float Y() const { return y; }
    float Z() const { return z; }
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    Vec3f operator+(const Vec3f& o) const { return Vec3f(X() + o.X(), Y() + o.Y(), Z() + o.Z()); }
    Vec3f operator-(const Vec3f& o) const { return Vec3f(X() - o.X(), Y() - o.Y(), Z() - o.Z()); }
    Vec3f operator*(const Vec3f& o) const { return Vec3f(x * o.x, y * o.y, z * o.z); }
    Vec3f operator*(float s) const { return Vec3f(x * s, y * s, z * s); }
    Vec3f operator*=(float s) { *this = *this * s; return *this; }
    Vec3f operator+=(const Vec3f& o) { Vec3f t = *this + o; *this = t; return t; }
    Vec3f operator-() const { return Vec3f(-x, -y, -z); }
    float Sum() const { return x + y + z; }
    const Vec3f& Ref() const { return *this; }
    float Length() const { return fn_8018CF54((*this * *this).Ref().Sum()); }
};
struct M33 : Mtx33 {
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    M33(float a, float b, float c, float d, float e, float f, float g, float h, float i) {
        m[0] = a; m[1] = b; m[2] = c;
        m[3] = d; m[4] = e; m[5] = f;
        m[6] = g; m[7] = h; m[8] = i;
    }
    // transpose of *this times r
    M33 TransposeMul(const M33& r) const {
        M33 t(m[0] * r.m[0] + m[3] * r.m[3] + m[6] * r.m[6],
              m[0] * r.m[1] + m[3] * r.m[4] + m[6] * r.m[7],
              m[0] * r.m[2] + m[3] * r.m[5] + m[6] * r.m[8],
              m[1] * r.m[0] + m[4] * r.m[3] + m[7] * r.m[6],
              m[1] * r.m[1] + m[4] * r.m[4] + m[7] * r.m[7],
              m[1] * r.m[2] + m[4] * r.m[5] + m[7] * r.m[8],
              m[2] * r.m[0] + m[5] * r.m[3] + m[8] * r.m[6],
              m[2] * r.m[1] + m[5] * r.m[4] + m[8] * r.m[7],
              m[2] * r.m[2] + m[5] * r.m[5] + m[8] * r.m[8]);
        return t;
    }
    // matrix times column vector
    Vec3f operator*(const Vec3f& v) const {
        return Vec3f(v.x * m[0] + v.y * m[1] + v.z * m[2],
                     v.x * m[3] + v.y * m[4] + v.z * m[5],
                     v.x * m[6] + v.y * m[7] + v.z * m[8]);
    }
    Vec3f Row2() const { return Vec3f(m[6], m[7], m[8]); }
    void SetRows(const Vec3f& x, const Vec3f& y, const Vec3f& z) {
        m[0] = x.x; m[1] = x.y; m[2] = x.z;
        m[3] = y.x; m[4] = y.y; m[5] = y.z;
        m[6] = z.x; m[7] = z.y; m[8] = z.z;
    }
};
struct M4;
extern "C" M4* fn_8000FBA0(M4*, const M4*);   // out-of-line copy of operator=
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
    M4 operator*(const M4& b) const
    {
        PORT_TEMP0(M4, r);
        r.Mul(*this, b);
        return r;
    }
    // the same product written out element by element
    M4 Times(const M4& b) const
    {
        PORT_TEMP0(M4, t);
        t.m[0][0] = m[0][0] * b.m[0][0] + m[0][1] * b.m[1][0] + m[0][2] * b.m[2][0];
        t.m[0][1] = m[0][0] * b.m[0][1] + m[0][1] * b.m[1][1] + m[0][2] * b.m[2][1];
        t.m[0][2] = m[0][0] * b.m[0][2] + m[0][1] * b.m[1][2] + m[0][2] * b.m[2][2];
        t.m[0][3] = 0.0f;
        t.m[1][0] = m[1][0] * b.m[0][0] + m[1][1] * b.m[1][0] + m[1][2] * b.m[2][0];
        t.m[1][1] = m[1][0] * b.m[0][1] + m[1][1] * b.m[1][1] + m[1][2] * b.m[2][1];
        t.m[1][2] = m[1][0] * b.m[0][2] + m[1][1] * b.m[1][2] + m[1][2] * b.m[2][2];
        t.m[1][3] = 0.0f;
        t.m[2][0] = m[2][0] * b.m[0][0] + m[2][1] * b.m[1][0] + m[2][2] * b.m[2][0];
        t.m[2][1] = m[2][0] * b.m[0][1] + m[2][1] * b.m[1][1] + m[2][2] * b.m[2][1];
        t.m[2][2] = m[2][0] * b.m[0][2] + m[2][1] * b.m[1][2] + m[2][2] * b.m[2][2];
        t.m[2][3] = 0.0f;
        t.m[3][0] = m[3][0] * b.m[0][0] + m[3][1] * b.m[1][0] + m[3][2] * b.m[2][0] + b.m[3][0];
        t.m[3][1] = m[3][0] * b.m[0][1] + m[3][1] * b.m[1][1] + m[3][2] * b.m[2][1] + b.m[3][1];
        t.m[3][2] = m[3][0] * b.m[0][2] + m[3][1] * b.m[1][2] + m[3][2] * b.m[2][2] + b.m[3][2];
        t.m[3][3] = 1.0f;
        return t;
    }
    void SetRot(const M33& r)
    {
        m[0][0] = r.m[0]; m[0][1] = r.m[1]; m[0][2] = r.m[2]; m[0][3] = 0.0f;
        m[1][0] = r.m[3]; m[1][1] = r.m[4]; m[1][2] = r.m[5]; m[1][3] = 0.0f;
        m[2][0] = r.m[6]; m[2][1] = r.m[7]; m[2][2] = r.m[8]; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetPos(const Vec3f& p) { m[3][0] = p.x; m[3][1] = p.y; m[3][2] = p.z; }
    void GetRot(M33& r) const
    {
        r.m[0] = m[0][0]; r.m[1] = m[0][1]; r.m[2] = m[0][2];
        r.m[3] = m[1][0]; r.m[4] = m[1][1]; r.m[5] = m[1][2];
        r.m[6] = m[2][0]; r.m[7] = m[2][1]; r.m[8] = m[2][2];
    }
};
// row vector times 3x3 matrix
static inline Vec3f operator*(const Vec3f& v, const M33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
struct Bone { M4 local; };
struct Node { char p0[0xd8]; GP(Bone) bone; };
struct Link { GP(Node) node; M33 rot; Vec3f pos; };
struct Path { char p0[8]; S32 count; GP(Link) links; GP(M4) view; };
extern "C" {
const M4* fn_802AE24C(Node*);
int fn_8020F088(M4*, M33*, Vec3f*, F32*, F32*, F32*, F32*, F32*, F32*);   // in a1=16 out a2=9 out a3=3 out a4=1 out a5=1 out a6=1 out a7=1 out a8=1 out a9=1
}

// Splits the frame of link 0 into rotation `rot`, scale and shear, and builds from the inverse scale and shear the
// corrected bone matrix `bone` and the inverse frame `inv`; *scale is the mean scale. Returns 0 for a degenerate frame.
extern "C" int fn_80240344(Path* p, F32* scale, M4* bone, M33* rot, M4* inv)
{
    PORT_TEMP0(M4, m);
    PORT_TEMP0(Vec3f, pos);
    PORT_TEMP0(F32, a); PORT_TEMP0(F32, b); PORT_TEMP0(F32, c);
    PORT_TEMP0(F32, d); PORT_TEMP0(F32, e); PORT_TEMP0(F32, f);
    Node* n = p->links[0].node;
    m = n->bone->local.Times(*fn_802AE24C(n)) * *p->view;
    fn_8020F088(&m, rot, &pos, &a, &b, &c, &d, &e, &f);
    if (IsZero(a, 1.0f) || IsZero(b, 1.0f) || IsZero(c, 1.0f)) return 0;
    M33 S;
    float sx = 1.0f / __builtin_fabsf(a);
    float sy = 1.0f / __builtin_fabsf(b);
    float sz = 1.0f / __builtin_fabsf(c);
    S.m[0] = sx; S.m[1] = 0.0f; S.m[2] = 0.0f;
    S.m[3] = -d * sx; S.m[4] = sy; S.m[5] = 0.0f;
    S.m[6] = (d * f - e) * sx; S.m[7] = -f * sy; S.m[8] = sz;
    bone->SetRot(S);
    bone->Mul(*bone, p->links[0].node->bone->local);
    M33 R;
    R = rot->TransposeMul(S);
    inv->SetRot(R);
    inv->SetPos(-pos * R);
    *scale = (__builtin_fabsf(a) + __builtin_fabsf(b) + __builtin_fabsf(c)) / 3.0f;
    return 1;
}
