#include "port/types.h"
struct Color {
    U8 r, g, b, a;
};
// Vertex buffer with a run-time layout: fields of vertex i live at data + stride * i + offset.
struct VbDesc { char pad[0x24]; S32 stride; S32 v28; GP(char) data; S32 size; S32 v34; S32 colorOff; };
struct VertBuf {
    GP(VbDesc) d;
    U32& ColorAt(int i) { return *(U32*)(d->data + (i * d->stride + d->colorOff)); }
};
extern "C" {
extern GP(VertBuf) lbl_804060E4;
extern S32 lbl_804060E8, lbl_804060EC;
void fn_802C0C7C(VertBuf*);
void fn_802C0E3C(VertBuf*);
}
static inline int Min(int a, int b) { if (a < b) return a; return b; }
static inline float Abs(float f) { return __builtin_fabs(f); }
static inline void Swap(Color& c) {
    U8 t = c.r; c.r = c.a; c.a = t;
    t = c.g; c.g = c.b; c.b = t;
}
static inline float Clamp(float v, float lo, float hi) { if (v < lo) v = lo; else if (v > hi) v = hi; return v; }
static inline float Fall(float d, float rad, float inv, float one)
{
    float f = one;
    d = Abs(d);
    if (d > rad) {
        f = one - (d - rad) * inv;
        if (f < 0.0f) f = 0.0f;
    }
    return f;
}
static inline int LerpI(int a, int b, float t) { return (int)((float)a + (float)(b - a) * t); }
union Pixel { U32 v; Color c; };
// Blends the colour into a square of the water surface around (cx, cz); every channel doubled, in reverse byte order.
extern "C" void fn_802F8990(U32 col, float cx, float cz, float rad, float width)
{
    Color c = *(Color*)&col;
    c.r = Min(c.r << 1, 0xff);
    c.g = Min(c.g << 1, 0xff);
    c.b = Min(c.b << 1, 0xff);
    c.a = Min(c.a << 1, 0xff);
    Swap(c);
    width = 1.0f / width;
    fn_802C0C7C(lbl_804060E4);
    float x = 0.0f;
    for (int i = 0; i < lbl_804060E8 + 1; i++) {
        float fx = Fall(x - cx, rad, width, 1.0f);
        float z = 0.0f;
        for (int j = 0; j < lbl_804060EC + 1; j++) {
            float fz = Fall(z - cz, rad, width, 1.0f);
            int k = j + i * (lbl_804060EC + 1);
            float s = Clamp(fx * fz, 0.0f, 1.0f);
            U32& q = lbl_804060E4->ColorAt(k);
            Pixel p;
            p.v = q;
            p.c.r = LerpI(p.c.r, c.r, s);
            p.c.g = LerpI(p.c.g, c.g, s);
            p.c.b = LerpI(p.c.b, c.b, s);
            p.c.a = LerpI(p.c.a, c.a, s);
            q = p.v;
            z += 1.0f / (float)lbl_804060EC;
        }
        x += 1.0f / (float)(lbl_804060E8 + 1);
    }
    fn_802C0E3C(lbl_804060E4);
}
