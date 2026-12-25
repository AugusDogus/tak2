#include "port/types.h"
struct Color {
    U8 r, g, b, a;
};
// Vertex buffer with a run-time layout: fields of vertex i live at data + stride * i + offset.
struct VbDesc { char pad[0x24]; S32 stride; S32 v28; GP(char) data; S32 size; S32 v34; S32 colorOff; };
struct VertBuf {
    GP(VbDesc) d;
    void SetColor(int i, U32 c) { *(U32*)(d->data + (i * d->stride + d->colorOff)) = c; }
};
extern "C" {
extern GP(VertBuf) lbl_804060E4;
extern S32 lbl_804060E8, lbl_804060EC;
extern U32 lbl_804060FC;
void fn_802C0C7C(VertBuf*);
void fn_802C0E3C(VertBuf*);
}
static inline int Min(int a, int b) { if (a < b) return a; return b; }
static inline void Swap(Color& c) {
    U8 t = c.r; c.r = c.a; c.a = t;
    t = c.g; c.g = c.b; c.b = t;
}
// Colour of the whole water surface: every channel doubled, stored in reverse byte order.
extern "C" void fn_802F8DF4(U32 col) {
    Color c = *(Color*)&col;
    c.r = Min(c.r << 1, 0xff);
    c.g = Min(c.g << 1, 0xff);
    c.b = Min(c.b << 1, 0xff);
    c.a = Min(c.a << 1, 0xff);
    Swap(c);
    fn_802C0C7C(lbl_804060E4);
    lbl_804060FC = col;
    for (int i = 0; i < lbl_804060E8 + 1; i++)
        for (int j = 0; j < lbl_804060EC + 1; j++)
            lbl_804060E4->SetColor(j + i * (lbl_804060EC + 1), *(U32*)&c);
    fn_802C0E3C(lbl_804060E4);
}
