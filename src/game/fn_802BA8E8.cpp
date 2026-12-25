#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct Vec3 {
    F32 x, y, z;
    Vec3() {}
    Vec3(float a, float b, float c) : x(a), y(b), z(c) {}
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    Vec3 operator*(float s) const { return Vec3(x * s, y * s, z * s); }
    Vec3 operator*=(float s) { *this = *this * s; return *this; }
};
struct Color4 {
    Vec3 rgb;
    F32 a;
    void Set(float r, float g, float b, float aa) { rgb.x = r; rgb.y = g; rgb.z = b; a = aa; }
};
// Assignment returns the plain base by value, copies go through Set.
struct Color : Color4 {
    Color() {}
    Color(float r, float g, float b, float aa) { Set(r, g, b, aa); }
    Color(const Color& o) { Set(o.rgb.x, o.rgb.y, o.rgb.z, o.a); }
    Color4 operator=(const Color& o) { Set(o.rgb.x, o.rgb.y, o.rgb.z, o.a); return *this; }
    Color& SetScale(const Color& p, float s) { Set(p.rgb.x * s, p.rgb.y * s, p.rgb.z * s, 1.0f); return *this; }
};
inline float R(const Color& c) { return c.rgb.x; }
inline float G(const Color& c) { return c.rgb.y; }
inline float B(const Color& c) { return c.rgb.z; }
inline Color& SetScale(Color& c, const Color& p, float s) { c.Set(R(p) * s, G(p) * s, B(p) * s, 1.0f); return c; }
inline Color Scale(const Color& p, float s) { Color c; return SetScale(c, p, s); }
struct Light {
    Color color;
    Vec3 pos;                            // +0x10
    char pad1c[0xc];
    Vec3 dir;                            // +0x28
    char pad34[0x18];
    S32 kind;                            // +0x4c
    F32 k0, k1, k2;                      // +0x50 distance attenuation
    char pad5c[4];
    F32 power;                           // +0x60
};
struct GXCol { U8 r, g, b, a; };
struct GXLight { U32 w[16]; };
struct Mtx44 {
    F32 m[16];
    Vec3 Point(const Vec3& s) const {
        return Vec3(s.x * m[0] + s.y * m[4] + s.z * m[8] + m[12], s.x * m[1] + s.y * m[5] + s.z * m[9] + m[13], s.x * m[2] + s.y * m[6] + s.z * m[10] + m[14]);
    }
    void Dir(Vec3& d, const Vec3& s) const {
        d.Set(s.x * m[0] + s.y * m[4] + s.z * m[8], s.x * m[1] + s.y * m[5] + s.z * m[9], s.x * m[2] + s.y * m[6] + s.z * m[10]);
    }
};
static inline float Min(float a, float b) { if (a < b) return a; return b; }
extern "C" {
extern Mtx44 lbl_803D5FB8;               // view matrix
extern U32 lbl_80406060;                 // lights in use (bit per slot)
void fn_8028ACEC(F32* a, F32* b);
void fn_8032182C(GXLight*, GXCol);
void fn_8032181C(GXLight*, float x, float y, float z);
void fn_803215A0(GXLight*, float a, float b, float c, float d, float e, float f);
void fn_80321838(GXLight*, unsigned mask);
}
// Set up GX light `slot` from the light description l: kind 0 = point light (position through the
// view matrix, distance attenuation scaled by k), kind 4 = directional light (direction pushed far
// away, colour scaled by the factor from fn_8028ACEC). Marks the slot in use and loads it.
extern "C" void fn_802BA8E8(int slot, Light* l, float k) {
    PORT_TEMP0(GXLight, obj);
    Color c;
    Vec3 p;
    GXCol col;
    PORT_TEMP0(F32, a);
    PORT_TEMP0(F32, b);
    switch (l->kind) {
    case 0:
        c = Scale(l->color, l->power);
        c = Color().SetScale(c, 1.1f);
        col.r = (int)(Min(c.rgb.x, 1.0f) * 255.0f);
        col.g = (int)(Min(c.rgb.y, 1.0f) * 255.0f);
        col.b = (int)(Min(c.rgb.z, 1.0f) * 255.0f);
        col.a = 0xff;
        fn_8032182C(&obj, col);
        p = lbl_803D5FB8.Point(l->pos);
        fn_8032181C(&obj, p.x, p.y, p.z);
        fn_803215A0(&obj, 3.0f, 0.0f, 0.0f, l->k0 * k, l->k1 * k, l->k2 * k);
        break;
    case 4:
        fn_8028ACEC(&a, &b);
        c = Scale(Scale(l->color, l->power), b);
        c = Color().SetScale(c, 1.1f);
        col.r = (int)(Min(c.rgb.x, 1.0f) * 255.0f);
        col.g = (int)(Min(c.rgb.y, 1.0f) * 255.0f);
        col.b = (int)(Min(c.rgb.z, 1.0f) * 255.0f);
        col.a = 0xff;
        fn_8032182C(&obj, col);
        lbl_803D5FB8.Dir(p, l->dir);
        p *= 1048576.0f;
        fn_8032181C(&obj, p.x, p.y, p.z);
        fn_803215A0(&obj, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    }
    lbl_80406060 |= 1 << slot;
    fn_80321838(&obj, 1 << slot);
}
