#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern F32 lbl_80384964[], lbl_80384968[], lbl_8038496C[], lbl_80384970[], lbl_80384974[], lbl_80384978[];   // 1.0, 1.1, 255, 3.0, 0.0, 2^20
extern F32 lbl_803D5FB8[];             // view matrix (affine 4x3 rows at +0x00/+0x10/+0x20, translation +0x30)
extern U32 lbl_80406060;            // lights in use (bit per slot)
void fn_8028ACEC(F32* a, F32* b);                      // out a1=1 a2=1
void fn_8032182C(void* lobj, void* color);                 // light colour in a2=1
void fn_8032181C(void* lobj, float x, float y, float z);   // light position
void fn_803215A0(void* lobj, float a, float b, float c, float d, float e, float f);   // attenuation
void fn_80321838(void* lobj, unsigned mask);               // load the light object
}

struct Col { unsigned char r, g, b, a; };
struct V4 {
    F32 x, y, z, w;
    V4() {}
    V4(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; }
    V4 operator*(float s) const { return V4(x * s, y * s, z * s, w); }
    V4 operator*=(float s) { *this = *this * s; return *this; }
};

// colour with the upper clamp the original applies before the byte conversion
static inline unsigned char Byte(float v) {
    float m = lbl_80384964[0];
    if (v < m) m = v;
    return (unsigned char)(int)(m * lbl_8038496C[0]);
}

static inline Col ToColV(V4 v) { Col c; c.r = Byte(v.x); c.g = Byte(v.y); c.b = Byte(v.z); c.a = 0xff; return c; }
static inline Col ToCol(const V4& v) {
    Col c;
    c.r = Byte(v.x);
    c.g = Byte(v.y);
    c.b = Byte(v.z);
    c.a = 0xff;
    return c;
}

// Set up GX light `slot` from the light description l: kind 0 = point light (position through the
// view matrix, distance attenuation scaled by f1), kind 4 = directional light (direction pushed far
// away, colour scaled by the factor from fn_8028ACEC). Marks the slot in use and loads it.
extern "C" void fn_802BA8E8(int slot, char* l, float k) {
    char lobj[0x40];
    int kind = F(int, l, 0x4c);
    if (kind == 0) {
        V4 t0 = V4(F(float, l, 0) * F(float, l, 0x60), F(float, l, 4) * F(float, l, 0x60), F(float, l, 8) * F(float, l, 0x60), lbl_80384964[0]);
        V4 c = t0;
        c = c * lbl_80384968[0];
        Col col = ToColV(c);
        fn_8032182C(lobj, &col);
        F32* M = lbl_803D5FB8;
        F32* p = (F32*)(l + 0x10);
        float x = p[0] * M[0] + p[1] * M[4] + p[2] * M[8] + M[12];
        float y = p[0] * M[1] + p[1] * M[5] + p[2] * M[9] + M[13];
        float z = p[0] * M[2] + p[1] * M[6] + p[2] * M[10] + M[14];
        fn_8032181C(lobj, x, y, z);
        fn_803215A0(lobj, lbl_80384970[0], lbl_80384974[0], lbl_80384974[0], F(float, l, 0x50) * k, F(float, l, 0x54) * k, F(float, l, 0x58) * k);
    } else if (kind == 4) {
        float a;
        float b;
        fn_8028ACEC(&a, &b);
        V4 c = V4(F(float, l, 0) * F(float, l, 0x60), F(float, l, 4) * F(float, l, 0x60), F(float, l, 8) * F(float, l, 0x60), lbl_80384964[0]);
        c = c * b;
        c = c * lbl_80384968[0];
        Col col = ToCol(c);
        fn_8032182C(lobj, &col);
        F32* M = lbl_803D5FB8;
        F32* p = (F32*)(l + 0x28);
        float x = (p[0] * M[0] + p[1] * M[4] + p[2] * M[8]) * lbl_80384978[0];
        float y = (p[0] * M[1] + p[1] * M[5] + p[2] * M[9]) * lbl_80384978[0];
        float z = (p[0] * M[2] + p[1] * M[6] + p[2] * M[10]) * lbl_80384978[0];
        fn_8032181C(lobj, x, y, z);
        fn_803215A0(lobj, lbl_80384964[0], lbl_80384974[0], lbl_80384974[0], lbl_80384964[0], lbl_80384974[0], lbl_80384974[0]);
    }
    unsigned mask = 1 << slot;
    lbl_80406060 |= mask;
    fn_80321838(lobj, mask);
}
