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
};

struct Vec4f {
    F32 x, y, z, w;
    Vec4f() {}
    Vec4f(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; }
};

// 3x3 matrix, 9 packed floats. Vec3f * Mtx33 treats the vector as a row vector.
struct Mtx33 {
    F32 m[9];
};

struct Vec3f {
    F32 x, y, z;

    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }

    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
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

#endif
