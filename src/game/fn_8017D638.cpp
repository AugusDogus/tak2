// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x14=1,a1+0x6fc8=100,a1+0x7164=60,a1+0x6fcc=40,a1+0x7168=30
// ppcdiff-run: --sane PPC_POKE=a1+0x14=1,a1+0x6fc8=0xffffff00,a1+0x7164=60,a1+0x6fcc=0xfffffff0,a1+0x7168=30,a1+0x11c=0x80ff7f00
// ppcdiff-run: --sane PPC_POKE=a1+0x14=1
// ppcdiff-run: --sane PPC_POKE=a1+0x14=0
#include "port/types.h"
#include "game/vtab.h"
struct Widget;
extern "C" {
void fn_802D3004(Widget*, float, float); // position
void fn_802D30D4(Widget*);               // size from the texture
void fn_802D31F4(Widget*, int);          // layer
void fn_802D3ED8(Widget*, int, U8, S8, S8);   // style
}
struct Widget {
    char pad0[0x14];
    S32 visible;                         // +0x14
    char pad18[4];
    S32 texW, texH;                      // +0x1c
    char pad24[8];
    F32 w, h;                            // +0x2c
    char pad34[0x110 - 0x34];
    S32 layer;                           // +0x110
    char pad114[4];
    S32 style;                           // +0x118
    U8 r, g, b, a;                       // +0x11c
    char pad120[0x198 - 0x120];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS6(k)
    virtual void Base();                 // 86
};
struct Bar : Widget {
    char pad19c[0x6fac - 0x19c];
    Widget left;                         // +0x6fac
    Widget right;                        // +0x7148
};
// Lay out a two-part bar widget: after the base update, when visible, the two parts share the widget's width in
// proportion to their texture widths and are scaled to its height by the first part's texture height; the second
// part is placed after the first; both get the widget's layer - 100 and its style values.
extern "C" void fn_8017D638(Bar* p)
{
    p->Base();
    if (!p->visible) return;
    float x = 0.0f;
    float k = p->w / ((float)p->left.texW + (float)p->right.texW);
    fn_802D30D4(&p->left);
    fn_802D30D4(&p->right);
    x = (float)p->left.texW * k;
    float w = (float)p->right.texW * k;
    k = p->h / p->left.h;
    p->left.w = x;
    p->right.w = w;
    p->left.h = (float)p->left.texH * k;
    p->right.h = (float)p->right.texH * k;
    float y = 0.0f;
    fn_802D3004(&p->left, y, y);
    fn_802D3004(&p->right, x, y);
    fn_802D31F4(&p->left, p->layer - 100);
    fn_802D31F4(&p->right, p->layer - 100);
    fn_802D3ED8(&p->left, p->style, p->r, p->g, p->b);
    fn_802D3ED8(&p->right, p->style, p->r, p->g, p->b);
}
