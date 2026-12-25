#ifndef MATH_COLOR_H
#define MATH_COLOR_H

#include "math/vec.h"
#include "game/check.h"

// Byte colour, as the graphics library reads it (descriptive name). It has no constructor: the original uses initialiser lists.
struct Color {
    U8 r, g, b, a;

    void Set(int ar, int ag, int ab, int aa) { r = ar; g = ag; b = ab; a = aa; }
    void Set(const Vec4f& v)   // from 0..1
    {
        r = (int)(v.x * 255.0f);
        g = (int)(v.y * 255.0f);
        b = (int)(v.z * 255.0f);
        a = (int)(v.w * 255.0f);
    }
    U32 Word() const { return *(U32*)this; }
};
SIZE_CHECK(Color, 4);

// Byte colour with alpha first, the order of the menu items (descriptive name).
struct ColorArgb {
    U8 a, r, g, b;
};
SIZE_CHECK(ColorArgb, 4);

// Float colour, 0..1, without constructors; the value that assignments of ColorF return (descriptive name).
struct Color4 {
    F32 r, g, b, a;

    void Set(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
    Vec3f& Rgb() { return *(Vec3f*)(void*)this; }
    const Vec3f& Rgb() const { return *(const Vec3f*)(const void*)this; }
};
SIZE_CHECK(Color4, 0x10);

// Float colour, 0..1, of the lights (descriptive name). Copies go through Set; an assignment returns the plain base by value.
struct ColorF : Color4 {
    ColorF() {}
    ColorF(float ar, float ag, float ab, float aa) { Set(ar, ag, ab, aa); }
    ColorF(const ColorF& o) { Set(o.r, o.g, o.b, o.a); }
    Color4 operator=(const ColorF& o) { Set(o.r, o.g, o.b, o.a); return *this; }

    float R() const { return r; }
    float G() const { return g; }
    float B() const { return b; }
    float A() const { return a; }
    const ColorF& Ref() const { return *this; }
    float Sum() const { return r + g + b; }
    ColorF& SetScale(const ColorF& p, float s) { Set(p.R() * s, p.G() * s, p.B() * s, 1.0f); return *this; }
    ColorF& SetProduct(const ColorF& p, const ColorF& o) { Set(p.R() * o.R(), p.G() * o.G(), p.B() * o.B(), p.A() * o.A()); return *this; }
};
SIZE_CHECK(ColorF, 0x10);

// Except for the product of two colours, the arithmetic gives alpha 1.
inline ColorF operator*(const ColorF& p, float s) { ColorF c; return c.SetScale(p, s); }
inline ColorF operator*(const ColorF& p, const ColorF& o) { ColorF c; return c.SetProduct(p, o); }
inline ColorF operator+(const ColorF& p, const ColorF& o) { return ColorF(p.R() + o.R(), p.G() + o.G(), p.B() + o.B(), 1.0f); }

// Float colour with alpha first, the order of the menu items (descriptive name).
struct ColorArgbF {
    F32 a, r, g, b;
};
SIZE_CHECK(ColorArgbF, 0x10);

#endif
