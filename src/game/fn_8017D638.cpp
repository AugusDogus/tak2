// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x14=1,a1+0x6fc8=100,a1+0x7164=60,a1+0x6fcc=40,a1+0x7168=30
// ppcdiff-run: --sane PPC_POKE=a1+0x14=1,a1+0x6fc8=0xffffff00,a1+0x7164=60,a1+0x6fcc=0xfffffff0,a1+0x7168=30,a1+0x11c=0x80ff7f00
// ppcdiff-run: --sane PPC_POKE=a1+0x14=1
// ppcdiff-run: --sane PPC_POKE=a1+0x14=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802D3004(void*, float, float);   // widget position
void fn_802D30D4(char*);
void fn_802D31F4(void*, int);            // widget layer
void fn_802D3ED8(void* p, int a, int b, int c, int d);
}
struct Widget {
    char pad[0x198];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS6(k)
    virtual void Base();                 // 86
};
// Lay out a two-part bar widget (w; parts +0x6fac and +0x7148): after the base update, when visible (+0x14), the
// two parts share the widget's width (+0x2c) in proportion to their texture widths (+0x1c of each part) and are
// scaled to its height (+0x30) by the first part's current height; the second part is placed after the first;
// both get the widget's layer - 100 and its style values (+0x118, +0x11c..+0x11e).
extern "C" void fn_8017D638(char* w)
{
    ((Widget*)w)->Base();
    if (F(S32, w, 0x14) == 0) return;
    char* a = w + 0x6fac;
    char* b = w + 0x7148;
    float k = F(F32, w, 0x2c) / ((float)F(S32, w, 0x6fc8) + (float)F(S32, w, 0x7164));
    fn_802D30D4(a);
    fn_802D30D4(b);
    float x = (float)F(S32, w, 0x6fc8) * k;
    float wb = (float)F(S32, w, 0x7164) * k;
    float k2 = F(F32, w, 0x30) / F(F32, w, 0x6fdc);
    float ha = (float)F(S32, w, 0x6fcc) * k2;
    float hb = (float)F(S32, w, 0x7168) * k2;
    F(F32, w, 0x6fd8) = x;
    F(F32, w, 0x7174) = wb;
    F(F32, w, 0x7178) = hb;
    F(F32, w, 0x6fdc) = ha;
    fn_802D3004(a, 0.0f, 0.0f);
    fn_802D3004(b, x, 0.0f);
    fn_802D31F4(a, F(S32, w, 0x110) - 100);
    fn_802D31F4(b, F(S32, w, 0x110) - 100);
    fn_802D3ED8(a, F(S32, w, 0x118), F(U8, w, 0x11c), F(S8, w, 0x11d), F(S8, w, 0x11e));
    fn_802D3ED8(b, F(S32, w, 0x118), F(U8, w, 0x11c), F(S8, w, 0x11d), F(S8, w, 0x11e));
}
