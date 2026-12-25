#ifndef MATH_MTX_H
#define MATH_MTX_H

#include "math/vec.h"
#include "game/check.h"

// 3x3 and 4x4 matrices. Vectors are rows: v * M, rows 0 to 2 are the x, y and z axes, row 3 of a 4x4 is the translation.
// Angles are radians. A setter writes its elements in ascending order, which the matched code needs.

struct Mtx44;
struct Mat33;

extern "C" {
float sinf(float);
float cosf(float);
// Library functions that the inline members call.
Mtx44* Mtx44__Copy(Mtx44* d, const Mtx44* s);          // the out-of-line element copy at the end of Mtx44::Mul
Mtx44* Mtx44__Copy2(Mtx44* d, const Mtx44* s);         // a second copy of it, used by Mtx44::MulFull
int Matrix__InvertAffine(const Mtx44* s, Mtx44* d);            // affine inverse; 0 when singular
int Matrix3__Transpose(const Mtx33* s, Mtx33* d);     // always 1
}

inline void Vec2f::Normalize() { Scale(1.0f / Length()); }

// 4x4 matrix, rows of 4 floats (descriptive name).
struct Mtx44 {
    F32 m[4][4];

    Mtx44() {}
    // Copies float by float (lfs/stfs). The copy constructor is the compiler's word copy, as in the original.
    Mtx44& operator=(const Mtx44& o)
    {
        m[0][0] = o.m[0][0]; m[0][1] = o.m[0][1]; m[0][2] = o.m[0][2]; m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0]; m[1][1] = o.m[1][1]; m[1][2] = o.m[1][2]; m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0]; m[2][1] = o.m[2][1]; m[2][2] = o.m[2][2]; m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0]; m[3][1] = o.m[3][1]; m[3][2] = o.m[3][2]; m[3][3] = o.m[3][3];
        return *this;
    }

    Mtx44& Ref() { return *this; }

    // Rows
    Vec3f Right() const { return Vec3f(m[0][0], m[0][1], m[0][2]); }
    Vec3f Up() const { return Vec3f(m[1][0], m[1][1], m[1][2]); }
    Vec3f Fwd() const { return Vec3f(m[2][0], m[2][1], m[2][2]); }
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
    Vec3f Row(int i) const { return Vec3f(m[i][0], m[i][1], m[i][2]); }
    void GetRow(int i, Vec3f& v) const { v.x = m[i][0]; v.y = m[i][1]; v.z = m[i][2]; }
    Vec3f Col2() const { return Vec3f(m[0][2], m[1][2], m[2][2]); }
    void SetRow(int i, const Vec3f& v) { m[i][0] = v.x; m[i][1] = v.y; m[i][2] = v.z; }
    void SetRight(const Vec3f& v) { m[0][0] = v.x; m[0][1] = v.y; m[0][2] = v.z; }
    void SetUp(const Vec3f& v) { m[1][0] = v.x; m[1][1] = v.y; m[1][2] = v.z; }
    void SetFwd(const Vec3f& v) { m[2][0] = v.x; m[2][1] = v.y; m[2][2] = v.z; }
    void SetPos(const Vec3f& v) { m[3][0] = v.x; m[3][1] = v.y; m[3][2] = v.z; }
    void SetPos(float x, float y, float z) { m[3][0] = x; m[3][1] = y; m[3][2] = z; }
    void SetRows(const Vec3f& a, const Vec3f& b, const Vec3f& c)
    {
        m[0][0] = a.x; m[0][1] = a.y; m[0][2] = a.z;
        m[1][0] = b.x; m[1][1] = b.y; m[1][2] = b.z;
        m[2][0] = c.x; m[2][1] = c.y; m[2][2] = c.z;
    }

    // The 3x3 part
    void GetRot(Mtx33& r) const
    {
        r.m[0] = m[0][0]; r.m[1] = m[0][1]; r.m[2] = m[0][2];
        r.m[3] = m[1][0]; r.m[4] = m[1][1]; r.m[5] = m[1][2];
        r.m[6] = m[2][0]; r.m[7] = m[2][1]; r.m[8] = m[2][2];
    }
    void SetRot(const Mtx44& o)   // keeps column 3 and the translation
    {
        m[0][0] = o.m[0][0]; m[0][1] = o.m[0][1]; m[0][2] = o.m[0][2];
        m[1][0] = o.m[1][0]; m[1][1] = o.m[1][1]; m[1][2] = o.m[1][2];
        SetRow(2, o.Row(2));
    }

    // Rotation without translation, in the store order of Quat__ToMatrix.
    void SetRot(float a, float b, float c, float d, float e, float f, float g, float h, float i)
    {
        m[0][0] = a; m[0][1] = b; m[0][2] = c; m[1][0] = d;
        m[0][3] = 0.0f;
        m[1][1] = e; m[1][2] = f; m[2][0] = g; m[2][1] = h; m[2][2] = i;
        m[3][3] = 1.0f;
        m[1][3] = 0.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f;
    }

    // Whole-matrix setters
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void Set(const Mtx33& r)
    {
        m[0][0] = r.m[0]; m[0][1] = r.m[1]; m[0][2] = r.m[2]; m[0][3] = 0.0f;
        m[1][0] = r.m[3]; m[1][1] = r.m[4]; m[1][2] = r.m[5]; m[1][3] = 0.0f;
        m[2][0] = r.m[6]; m[2][1] = r.m[7]; m[2][2] = r.m[8]; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetByValue(Mat33 r);   // copies its argument first (proved by ObbObbPair__GetContact); defined below
    void Set(const Mtx33& r, const Vec3f& t)
    {
        m[0][0] = r.m[0]; m[0][1] = r.m[1]; m[0][2] = r.m[2]; m[0][3] = 0.0f;
        m[1][0] = r.m[3]; m[1][1] = r.m[4]; m[1][2] = r.m[5]; m[1][3] = 0.0f;
        m[2][0] = r.m[6]; m[2][1] = r.m[7]; m[2][2] = r.m[8]; m[2][3] = 0.0f;
        m[3][0] = t.x; m[3][1] = t.y; m[3][2] = t.z; m[3][3] = 1.0f;
    }
    void SetScale(float x, float y, float z)
    {
        m[0][0] = x; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = y; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = z; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    Mtx44& SetScaleY(float y)   // returns itself so that it can be the argument of Mul (proved by WorldSpaceDistortion__BuildVertices)
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = y; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
        return *this;
    }
    void SetTranslate(float x, float y, float z)
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = x; m[3][1] = y; m[3][2] = z; m[3][3] = 1.0f;
    }
    void SetTranslate(const Vec3f& p)
    {
        float x = p.x, y = p.y, z = p.z;
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = x; m[3][1] = y; m[3][2] = z; m[3][3] = 1.0f;
    }
    void SetRotX(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotY(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotZ(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // *this = a * b for affine matrices (column 3 is not read).
    void Mul(const Mtx44& a, const Mtx44& b)
    {
        PORT_TEMP0(Mtx44, t);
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
        Mtx44__Copy(this, &t);
    }
    // *this = a * b with all 16 elements (projections).
    void MulFull(const Mtx44& a, const Mtx44& b)
    {
        PORT_TEMP0(Mtx44, r);
        float b00 = b.m[0][0], b01 = b.m[0][1], b02 = b.m[0][2], b03 = b.m[0][3];
        float b10 = b.m[1][0], b11 = b.m[1][1], b12 = b.m[1][2], b13 = b.m[1][3];
        float b20 = b.m[2][0], b21 = b.m[2][1], b22 = b.m[2][2], b23 = b.m[2][3];
        float b30 = b.m[3][0], b31 = b.m[3][1], b32 = b.m[3][2], b33 = b.m[3][3];
        float x, y, z, w;
        x = a.m[0][0]; y = a.m[0][1]; z = a.m[0][2]; w = a.m[0][3];
        r.m[0][0] = x * b00 + y * b10 + z * b20 + w * b30;
        r.m[0][1] = x * b01 + y * b11 + z * b21 + w * b31;
        r.m[0][2] = x * b02 + y * b12 + z * b22 + w * b32;
        r.m[0][3] = x * b03 + y * b13 + z * b23 + w * b33;
        x = a.m[1][0]; y = a.m[1][1]; z = a.m[1][2]; w = a.m[1][3];
        r.m[1][0] = x * b00 + y * b10 + z * b20 + w * b30;
        r.m[1][1] = x * b01 + y * b11 + z * b21 + w * b31;
        r.m[1][2] = x * b02 + y * b12 + z * b22 + w * b32;
        r.m[1][3] = x * b03 + y * b13 + z * b23 + w * b33;
        x = a.m[2][0]; y = a.m[2][1]; z = a.m[2][2]; w = a.m[2][3];
        r.m[2][0] = x * b00 + y * b10 + z * b20 + w * b30;
        r.m[2][1] = x * b01 + y * b11 + z * b21 + w * b31;
        r.m[2][2] = x * b02 + y * b12 + z * b22 + w * b32;
        r.m[2][3] = x * b03 + y * b13 + z * b23 + w * b33;
        x = a.m[3][0]; y = a.m[3][1]; z = a.m[3][2]; w = a.m[3][3];
        r.m[3][0] = x * b00 + y * b10 + z * b20 + w * b30;
        r.m[3][1] = x * b01 + y * b11 + z * b21 + w * b31;
        r.m[3][2] = x * b02 + y * b12 + z * b22 + w * b32;
        r.m[3][3] = x * b03 + y * b13 + z * b23 + w * b33;
        Mtx44__Copy2(this, &r);
    }
    Mtx44 operator*(const Mtx44& b) const { PORT_TEMP0(Mtx44, r); r.Mul(*this, b); return r; }
    Mtx44 TimesFull(const Mtx44& b) const { PORT_TEMP0(Mtx44, r); r.MulFull(*this, b); return r; }
    Mtx44 Times(const Mtx44& b) const;      // the product of operator*, inline in math/mtx_times.h

    // Rotation about z, then x, then y.
    void SetEulerZXY(const Vec3f& a)
    {
        PORT_TEMP0(Mtx44, tx);
        Mtx44& x = tx;
        PORT_TEMP0(Mtx44, y);
        PORT_TEMP0(Mtx44, z);
        PORT_TEMP0(Mtx44, t);
        x.SetRotX(a.x);
        y.SetRotY(a.y);
        z.SetRotZ(a.z);
        t.Mul(x, y);
        Mul(z, t);
    }
    // Rotation about y, then x, then z.
    void SetEulerYXZ(const Vec3f& a)
    {
        PORT_TEMP0(Mtx44, tx);
        Mtx44& x = tx;
        PORT_TEMP0(Mtx44, y);
        PORT_TEMP0(Mtx44, z);
        PORT_TEMP0(Mtx44, t);
        x.SetRotX(a.x);
        y.SetRotY(a.y);
        z.SetRotZ(a.z);
        t.Mul(x, z);
        Mul(y, t);
    }

    // *this = a * inverse(p) for a rotation and translation p.
    void MulInverse(const Mtx44& a, const Mtx44& p)
    {
        PORT_TEMP0(Mtx44, r);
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
    // *this * inverse(p), by value.
    Mtx44 RelativeTo(const Mtx44& p) const
    {
        const Mtx44& a = *this;
        PORT_TEMP0(Mtx44, r);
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
        return r;
    }
    // inverse(*this) * a for a rotation and translation *this.
    Mtx44 InverseMul(const Mtx44& a) const
    {
        PORT_TEMP0(Mtx44, t);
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
        float d0 = m[3][0] * m[0][0] + m[3][1] * m[0][1] + m[3][2] * m[0][2];
        float d1 = m[3][0] * m[1][0] + m[3][1] * m[1][1] + m[3][2] * m[1][2];
        float d2 = m[3][0] * m[2][0] + m[3][1] * m[2][1] + m[3][2] * m[2][2];
        t.m[3][0] = a.m[3][0] - d0 * a00 - d1 * a10 - d2 * a20;
        t.m[3][1] = a.m[3][1] - d0 * a01 - d1 * a11 - d2 * a21;
        t.m[3][2] = a.m[3][2] - d0 * a02 - d1 * a12 - d2 * a22;
        t.m[3][3] = 1.0f;
        return t;
    }
    // Inverts in place; 0 and unchanged when singular.
    int Invert()
    {
        PORT_TEMP0(Mtx44, t);
        if (!Matrix__InvertAffine(this, &t)) return 0;
        *this = t;
        return 1;
    }

    // Pre: applied before this matrix; Post: after it.
    void PreScale(float k) { PORT_TEMP0(Mtx44, s); s.SetScale(k, k, k); Mul(s, *this); }
    void PreScale(const Vec3f& v) { PORT_TEMP0(Mtx44, s); s.SetScale(v.x, v.y, v.z); Mul(s, *this); }
    void PreTranslate(const Vec3f& v) { PORT_TEMP0(Mtx44, s); s.SetTranslate(v.x, v.y, v.z); Mul(s, *this); }
    void PostScale(float k) { PORT_TEMP0(Mtx44, s); s.SetScale(k, k, k); Mul(*this, s); }
    void PostScale(float x, float y, float z) { PORT_TEMP0(Mtx44, s); s.SetScale(x, y, z); Mul(*this, s); }
    void PostScale(const Vec3f& v) { PORT_TEMP0(Mtx44, s); s.SetScale(v.x, v.y, v.z); Mul(*this, s); }
    void PostTranslate(float x, float y, float z) { PORT_TEMP0(Mtx44, s); s.SetTranslate(x, y, z); Mul(*this, s); }
    void PostTranslate(const Vec3f& v) { PORT_TEMP0(Mtx44, s); s.SetTranslate(v.x, v.y, v.z); Mul(*this, s); }
    void RotateX(float a) { PORT_TEMP0(Mtx44, r); r.Ref().SetRotX(a); Mul(*this, r); }
    void RotateY(float a) { PORT_TEMP0(Mtx44, r); r.Ref().SetRotY(a); Mul(*this, r); }
    void RotateZ(float a) { PORT_TEMP0(Mtx44, r); r.Ref().SetRotZ(a); Mul(*this, r); }

    // Points and directions. Transform reads v again for every row, TransformOnce reads it into locals first.
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
    Vec3f TransformOnce(const Vec3f& v) const
    {
        float x = v.x, y = v.y, z = v.z;
        return Vec3f(x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0],
                     x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1],
                     x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2]);
    }
    Vec3f Rotate(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2]);
    }
    // By the transposed 3x3 part: the inverse of Rotate.
    Vec3f Unrotate(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[0][1] + v.z * m[0][2],
                     v.x * m[1][0] + v.y * m[1][1] + v.z * m[1][2],
                     v.x * m[2][0] + v.y * m[2][1] + v.z * m[2][2]);
    }
    // World point to the space of a rotation and translation.
    Vec3f ToLocal(const Vec3f& v) const
    {
        float x = v.x - m[3][0], y = v.y - m[3][1], z = v.z - m[3][2];
        return Vec3f(x * m[0][0] + y * m[0][1] + z * m[0][2],
                     x * m[1][0] + y * m[1][1] + z * m[1][2],
                     x * m[2][0] + y * m[2][1] + z * m[2][2]);
    }
    void ToLocal(Vec3f& out, const Vec3f& v) const
    {
        float x = v.x - m[3][0], y = v.y - m[3][1], z = v.z - m[3][2];
        out.Set(x * m[0][0] + y * m[0][1] + z * m[0][2],
                x * m[1][0] + y * m[1][1] + z * m[1][2],
                x * m[2][0] + y * m[2][1] + z * m[2][2]);
    }
};
SIZE_CHECK(Mtx33, 0x24);
SIZE_CHECK(Mtx44, 0x40);

// Members of Mtx33 (declared in math/vec.h).
inline Vec3f Mtx33::Right() const { return Vec3f(m[0], m[1], m[2]); }
inline Vec3f Mtx33::Up() const { return Vec3f(m[3], m[4], m[5]); }
inline Vec3f Mtx33::Fwd() const { return Vec3f(m[6], m[7], m[8]); }
inline Vec3f Mtx33::Row(int i) const { return Vec3f(m[i * 3], m[i * 3 + 1], m[i * 3 + 2]); }
inline Vec3f Mtx33::Col(int i) const { return Vec3f(m[i], m[i + 3], m[i + 6]); }
// Row chosen by a switch (proved by TetherCamera__PlaceBeside).
inline void Mtx33::GetAxis(int i, Vec3f& v) const
{
    switch (i) {
    case 0:
    default: v.Set(m[0], m[1], m[2]); break;
    case 1: v.Set(m[3], m[4], m[5]); break;
    case 2: v.Set(m[6], m[7], m[8]); break;
    }
}
inline void Mtx33::SetRow(int i, const Vec3f& v) { m[i * 3] = v.x; m[i * 3 + 1] = v.y; m[i * 3 + 2] = v.z; }
inline void Mtx33::SetCol(int i, const Vec3f& v) { m[i] = v.x; m[i + 3] = v.y; m[i + 6] = v.z; }
inline void Mtx33::SetRows(const Vec3f& a, const Vec3f& b, const Vec3f& c)
{
    m[0] = a.x; m[1] = a.y; m[2] = a.z;
    m[3] = b.x; m[4] = b.y; m[5] = b.z;
    m[6] = c.x; m[7] = c.y; m[8] = c.z;
}
inline void Mtx33::SetCols(const Vec3f& a, const Vec3f& b, const Vec3f& c)
{
    m[0] = a.x; m[3] = a.y; m[6] = a.z;
    m[1] = b.x; m[4] = b.y; m[7] = b.z;
    m[2] = c.x; m[5] = c.y; m[8] = c.z;
}
inline void Mtx33::Set(float a, float b, float c, float d, float e, float f, float g, float h, float i)
{
    m[0] = a; m[1] = b; m[2] = c;
    m[3] = d; m[4] = e; m[5] = f;
    m[6] = g; m[7] = h; m[8] = i;
}
inline void Mtx33::Set(const Mtx44& o)
{
    m[0] = o.m[0][0]; m[1] = o.m[0][1]; m[2] = o.m[0][2];
    m[3] = o.m[1][0]; m[4] = o.m[1][1]; m[5] = o.m[1][2];
    m[6] = o.m[2][0]; m[7] = o.m[2][1]; m[8] = o.m[2][2];
}
inline void Mtx33::SetIdentity()
{
    m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
    m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
    m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
}
inline void Mtx33::SetZero()
{
    m[0] = 0.0f; m[1] = 0.0f; m[2] = 0.0f;
    m[3] = 0.0f; m[4] = 0.0f; m[5] = 0.0f;
    m[6] = 0.0f; m[7] = 0.0f; m[8] = 0.0f;
}
inline void Mtx33::SetDiag(float a, float b, float c)
{
    m[0] = a; m[1] = 0.0f; m[2] = 0.0f;
    m[3] = 0.0f; m[4] = b; m[5] = 0.0f;
    m[6] = 0.0f; m[7] = 0.0f; m[8] = c;
}
// The matrix of a cross product: v * M is Cross(w, v).
inline void Mtx33::SetSkew(const Vec3f& w)
{
    m[0] = 0.0f; m[1] = w.z; m[2] = -w.y;
    m[3] = -w.z; m[4] = 0.0f; m[5] = w.x;
    m[6] = w.y; m[7] = -w.x; m[8] = 0.0f;
}
inline void Mtx33::SetTransposed(const Mtx33& o)
{
    m[0] = o.m[0]; m[1] = o.m[3]; m[2] = o.m[6];
    m[3] = o.m[1]; m[4] = o.m[4]; m[5] = o.m[7];
    m[6] = o.m[2]; m[7] = o.m[5]; m[8] = o.m[8];
}
inline void Mtx33::SetRotX(float a)
{
    float s = sinf(a);
    float c = cosf(a);
    m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
    m[3] = 0.0f; m[4] = c; m[5] = s;
    m[6] = 0.0f; m[7] = -s; m[8] = c;
}
inline void Mtx33::SetRotY(float a)
{
    float s = sinf(a);
    float c = cosf(a);
    m[0] = c; m[1] = 0.0f; m[2] = -s;
    m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
    m[6] = s; m[7] = 0.0f; m[8] = c;
}
inline void Mtx33::SetRotZ(float a)
{
    float s = sinf(a);
    float c = cosf(a);
    m[0] = c; m[1] = s; m[2] = 0.0f;
    m[3] = -s; m[4] = c; m[5] = 0.0f;
    m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
}
// Rotation about x, then z, then y.
inline void Mtx33::SetEuler(const Vec3f& a)
{
    float x = a.x;
    float sa = sinf(x), ca = cosf(x);
    float y = a.y;
    float sb = sinf(y), cb = cosf(y);
    float z = a.z;
    float sc = sinf(z), cc = cosf(z);
    m[0] = cb * cc; m[1] = sc; m[2] = -sb * cc;
    m[3] = -ca * cb * sc + sa * sb; m[4] = ca * cc; m[5] = ca * sb * sc + sa * cb;
    m[6] = sa * cb * sc + ca * sb; m[7] = -sa * cc; m[8] = -sa * sb * sc + ca * cb;
}
// Mtx33 as a value: with constructors and an element-wise assignment (descriptive name). Locals, results of the operators and members
// that the original assigns with lfs/stfs have this type. The copy constructor is the compiler's word copy.
struct Mat33 : Mtx33 {
    Mat33() {}
    explicit Mat33(const Vec3f& s)   // scale
    {
        m[0] = s.x; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = s.y; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = s.z;
    }
    explicit Mat33(const Mtx44& o)
    {
        m[0] = o.m[0][0]; m[1] = o.m[0][1]; m[2] = o.m[0][2];
        m[3] = o.m[1][0]; m[4] = o.m[1][1]; m[5] = o.m[1][2];
        m[6] = o.m[2][0]; m[7] = o.m[2][1]; m[8] = o.m[2][2];
    }
    Mat33(float a, float b, float c, float d, float e, float f, float g, float h, float i)
    {
        m[0] = a; m[1] = b; m[2] = c;
        m[3] = d; m[4] = e; m[5] = f;
        m[6] = g; m[7] = h; m[8] = i;
    }
    Mat33& operator=(const Mat33& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
    Mat33& operator=(const Mtx33& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
    Mat33& Ref() { return *this; }
};
SIZE_CHECK(Mat33, 0x24);

inline void Mtx44::SetByValue(Mat33 r)
{
    m[0][0] = r.m[0]; m[0][1] = r.m[1]; m[0][2] = r.m[2]; m[0][3] = 0.0f;
    m[1][0] = r.m[3]; m[1][1] = r.m[4]; m[1][2] = r.m[5]; m[1][3] = 0.0f;
    m[2][0] = r.m[6]; m[2][1] = r.m[7]; m[2][2] = r.m[8]; m[2][3] = 0.0f;
    m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
}
// *this = *this * r
inline void Mtx33::Mul(const Mtx33& r)
{
    PORT_TEMP0(Mat33, t);
    t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
    t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
    t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
    t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
    t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
    t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
    t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
    t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
    t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
    Assign(t);
}
inline Mat33 Mtx33::operator*(const Mtx33& r) const
{
    PORT_TEMP0(Mat33, t);
    t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
    t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
    t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
    t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
    t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
    t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
    t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
    t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
    t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
    return t;
}
// *this * transposed(r)
inline Mat33 Mtx33::MulT(const Mtx33& r) const
{
    PORT_TEMP0(Mat33, t);
    t.m[0] = m[0] * r.m[0] + m[1] * r.m[1] + m[2] * r.m[2];
    t.m[1] = m[0] * r.m[3] + m[1] * r.m[4] + m[2] * r.m[5];
    t.m[2] = m[0] * r.m[6] + m[1] * r.m[7] + m[2] * r.m[8];
    t.m[3] = m[3] * r.m[0] + m[4] * r.m[1] + m[5] * r.m[2];
    t.m[4] = m[3] * r.m[3] + m[4] * r.m[4] + m[5] * r.m[5];
    t.m[5] = m[3] * r.m[6] + m[4] * r.m[7] + m[5] * r.m[8];
    t.m[6] = m[6] * r.m[0] + m[7] * r.m[1] + m[8] * r.m[2];
    t.m[7] = m[6] * r.m[3] + m[7] * r.m[4] + m[8] * r.m[5];
    t.m[8] = m[6] * r.m[6] + m[7] * r.m[7] + m[8] * r.m[8];
    return t;
}
inline Mat33 Mtx33::operator*(float s) const
{
    PORT_TEMP0(Mat33, t);
    t.m[0] = m[0] * s;
    t.m[1] = m[1] * s;
    t.m[2] = m[2] * s;
    t.m[3] = m[3] * s;
    t.m[4] = m[4] * s;
    t.m[5] = m[5] * s;
    t.m[6] = m[6] * s;
    t.m[7] = m[7] * s;
    t.m[8] = m[8] * s;
    return t;
}
inline Mtx33& Mtx33::operator+=(const Mtx33& r)
{
    m[0] += r.m[0]; m[1] += r.m[1]; m[2] += r.m[2];
    m[3] += r.m[3]; m[4] += r.m[4]; m[5] += r.m[5];
    m[6] += r.m[6]; m[7] += r.m[7]; m[8] += r.m[8];
    return *this;
}
inline void Mtx33::Scale(float k)
{
    m[0] *= k; m[1] *= k; m[2] *= k;
    m[3] *= k; m[4] *= k; m[5] *= k;
    m[6] *= k; m[7] *= k; m[8] *= k;
}
inline void Mtx33::RotateX(float a) { Mat33 t; t.Ref().SetRotX(a); Mul(t); }
inline void Mtx33::RotateY(float a) { Mat33 t; t.Ref().SetRotY(a); Mul(t); }
inline void Mtx33::RotateZ(float a) { Mat33 t; t.Ref().SetRotZ(a); Mul(t); }
// The rotation of SetEuler, made of three products.
inline void Mtx33::SetEulerSteps(const Vec3f& a)
{
    SetRotX(a.x);
    RotateZ(a.z);
    RotateY(a.y);
}
// Inverse of a rotation.
inline void Mtx33::Invert() { PORT_TEMP0(Mat33, inv); if (Matrix3__Transpose(this, &inv)) Assign(inv); }

// The same product as operator*, built by the constructor.
inline Mat33 Mtx33::Times(const Mtx33& r) const
{
    Mat33 t(m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6], m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7],
                m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8], m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6],
                m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7], m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8],
                m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6], m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7],
                m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8]);
    return t;
}
inline Mat33 Mtx33::Transposed() const { return Mat33(m[0], m[3], m[6], m[1], m[4], m[7], m[2], m[5], m[8]); }

// Determinants of the 2x2 matrix (a b, c d) and of the 3x3 matrix given by rows.
inline float Det2(float a, float b, float c, float d) { return a * d - c * b; }
inline float Det3(float m0, float m1, float m2, float m3, float m4, float m5, float m6, float m7, float m8)
{
    return m0 * Det2(m4, m5, m7, m8) - m1 * Det2(m3, m5, m6, m8) + m2 * Det2(m3, m4, m6, m7);
}
inline float Mtx33::Det() const { return Det3(m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8]); }

// v times the transposed matrix: world to local for a rotation. The two differ in the order of their arguments, which decides
// the load order of an unnamed v.
inline Vec3f MulRows(const Vec3f& v, const Mtx33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
inline Vec3f operator*(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
// Point times affine matrix.
inline Vec3f operator*(const Vec3f& v, const Mtx44& M)
{
    return Vec3f(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + M.m[3][0],
                 v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + M.m[3][1],
                 v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + M.m[3][2]);
}

// Sets out to v turned by the matrix. Returns it by value as well; the unused copy is in the original.
static inline Vec3f RotateTo(Vec3f& out, const Vec3f& v, const Mtx44& m)
{
    out.Set(v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0],
            v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1],
            v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2]);
    return out;
}

#endif
