#ifndef MATH_VEC_H
#define MATH_VEC_H

#include "port/types.h"   // F32 / GP(): plain typedefs in the matching build, big-endian wrappers in the host build

// Shared vector/matrix types reconstructed from matched code. Member shapes matter for codegen
// (GCC 2.95 inlining): operators build results with the 3-float constructor, and operator*=
// returns by VALUE, as the original does. Keep new members inline and in this style.

extern "C" float sqrtf(float x);  // sqrtf (libm)

// Float literals land in the including TU's .rodata. A single-function unit cannot own the
// original TU's constant pool, so it can point these at the original constants instead,
// e.g. `extern "C" float lbl_80347410[]; #define VEC_ONE lbl_80347410[0]` before including.
#ifndef VEC_ONE
#define VEC_ONE 1.0f
#endif

// True if f is zero/denormal, or negligible relative to ref (compares float exponents).
inline bool IsZero(float f, float ref) {
    unsigned e = (*(unsigned*)&f >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&ref >> 23) & 0xff) >= e + 127;
    return true;
}

struct Vec2f {
    F32 x, y;
    Vec2f() {}
    Vec2f(float ax, float ay) { x = ax; y = ay; }

    void Set(float ax, float ay) { x = ax; y = ay; }
    void Zero() { y = 0.0f; x = 0.0f; }
    void Scale(float k) { x *= k; y *= k; }
    float Dot(const Vec2f& o) const { return x * o.x + y * o.y; }
    float LenSq() const { return x * x + y * y; }
    float Length() const { return sqrtf(LenSq()); }
    void Normalize();                                     // math/mtx.h
    void SetPerp(const Vec2f& o) { x = o.y; y = -o.x; }   // o turned by a quarter
    const Vec2f& Ref() const { return *this; }
    // The results are named locals, not the 2-float constructor (proved by ZiplineChain__Step).
    Vec2f operator+(const Vec2f& o) const { Vec2f r; r.x = x + o.x; r.y = y + o.y; return r; }
    Vec2f operator-(const Vec2f& o) const { Vec2f r; r.x = x - o.x; r.y = y - o.y; return r; }
    void operator*=(float k) { x *= k; y *= k; }
    void operator-=(const Vec2f& o) { x -= o.x; y -= o.y; }
};

struct Vec4f {
    F32 x, y, z, w;
    Vec4f() {}
    Vec4f(float ax, float ay, float az, float aw = 1.0f) { x = ax; y = ay; z = az; w = aw; }

    float X() const { return x; }
    float Y() const { return y; }
    float Z() const { return z; }
    float W() const { return w; }
    const Vec4f& Ref() const { return *this; }
    void Set(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; }
    void Assign(const Vec4f& o) { Set(o.X(), o.Y(), o.Z(), o.W()); }
    // Homogeneous points: the arithmetic uses x, y, z and gives w = 1.
    Vec4f operator+(const Vec4f& o) const { return Vec4f(X() + o.X(), Y() + o.Y(), Z() + o.Z()); }
    Vec4f operator-(const Vec4f& o) const { return Vec4f(X() - o.X(), Y() - o.Y(), Z() - o.Z()); }
    Vec4f operator*(float s) const { return Vec4f(X() * s, Y() * s, Z() * s); }
    Vec4f operator+=(const Vec4f& o) { Assign((*this + o).Ref()); return *this; }
    Vec4f operator*=(float s) { Assign((*this * s).Ref()); return *this; }
};

struct Vec3f;
struct Mtx44;
struct Mat33;

// 3x3 matrix, 9 packed floats. Vec3f * Mtx33 treats the vector as a row vector.
// The members are defined in math/mtx.h: include it to use them.
// It has no constructor or operator= on purpose: either one changes how g++ copies it. Mat33 (math/mtx.h) is the same matrix with both.
struct Mtx33 {
    F32 m[9];

    // Copies float by float (lfs/stfs); a plain assignment of an Mtx33 copies words.
    Mtx33& Assign(const Mtx33& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }

    Mtx33& Ref() { return *this; }
    Vec3f Right() const;
    Vec3f Up() const;
    Vec3f Fwd() const;
    Vec3f Row(int i) const;
    Vec3f Col(int i) const;
    void GetAxis(int i, Vec3f& v) const;
    float Det() const;

    void Set(float a, float b, float c, float d, float e, float f, float g, float h, float i);
    void Set(const Mtx44& o);
    void SetIdentity();
    void SetZero();
    void SetDiag(float a, float b, float c);
    void SetRow(int i, const Vec3f& v);
    void SetCol(int i, const Vec3f& v);
    void SetRows(const Vec3f& a, const Vec3f& b, const Vec3f& c);
    void SetCols(const Vec3f& a, const Vec3f& b, const Vec3f& c);
    void SetSkew(const Vec3f& w);
    void SetTransposed(const Mtx33& o);
    void SetRotX(float a);
    void SetRotY(float a);
    void SetRotZ(float a);
    void SetEuler(const Vec3f& a);
    void SetEulerSteps(const Vec3f& a);

    void Mul(const Mtx33& r);
    void RotateX(float a);
    void RotateY(float a);
    void RotateZ(float a);
    void Scale(float k);
    void Invert();
    Mtx33& operator+=(const Mtx33& r);
    Mat33 operator*(const Mtx33& r) const;
    Mat33 operator*(float s) const;
    Mat33 Times(const Mtx33& r) const;
    Mat33 MulT(const Mtx33& r) const;
    Mat33 Transposed() const;
};

struct Vec3f {
    F32 x, y, z;

    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }

    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    void SetX(float v) { x = v; }
    void SetY(float v) { y = v; }
    void SetZ(float v) { z = v; }
    void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
    float X() const { return x; }
    float Y() const { return y; }
    float Z() const { return z; }
    Vec3f& operator=(Vec4f v) { x = v.x; y = v.y; z = v.z; return *this; }

    Vec3f operator+(const Vec3f& o) const { return Vec3f(x + o.x, y + o.y, z + o.z); }
    Vec3f operator-(const Vec3f& o) const { return Vec3f(x - o.x, y - o.y, z - o.z); }
    Vec3f operator*(const Vec3f& o) const { return Vec3f(x * o.x, y * o.y, z * o.z); }
    Vec3f operator*(float s) const { return Vec3f(x * s, y * s, z * s); }
    Vec3f operator*(const Mtx33& M) const {
        return Vec3f(x * M.m[0] + y * M.m[3] + z * M.m[6],
                     x * M.m[1] + y * M.m[4] + z * M.m[7],
                     x * M.m[2] + y * M.m[5] + z * M.m[8]);
    }
    Vec3f operator*=(float s) { *this = *this * s; return *this; }  // by value, as in the original
    // Returns the sum by value through a temporary, as in the original (Planetarium__TowerFindGunkBonePosHide).
    Vec3f operator+=(const Vec3f& o) { Vec3f t = *this + o; *this = t; return t; }

    float Sum() const { return x + y + z; }
    // Ref() matters: the original sums through a reference to the squared temporary.
    const Vec3f& Ref() const { return *this; }
    float Length() const { return sqrtf((*this * *this).Ref().Sum()); }
    void Normalize() {
        float l = Length();
        if (!IsZero(l, VEC_ONE)) *this *= VEC_ONE / l;
    }
};

inline bool operator==(const Vec3f& a, const Vec3f& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }

// A vector without a constructor, for tables: the compiler writes them into .data, those with a Vec3f are filled at the start of the program.
struct Vec3Data {
    F32 x, y, z;

    operator const Vec3f&() const { return *(const Vec3f*)this; }
};

#endif
