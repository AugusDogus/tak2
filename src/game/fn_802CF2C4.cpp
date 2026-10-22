#include "port/types.h"
#include "game/vtab.h"
struct SubV {
    char d[0x198];
    VS1(f0)
    virtual void s1(int a, int b, int c, int d, int e);
    VS8(f1)
    VS8(f2)
    VS5(f3)
    virtual void s23(float a, float b);
};
struct Sub : SubV { char e[0]; };
struct P { char a[0x204]; Sub sub[2]; };
struct Ov {
    char d[0x198];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS8(f4)
    VS8(f5)
    VS8(f6)
    VS8(f7)
    VS8(f8)
    VS8(f9)
    VS8(f10)
    VS8(f11)
    VS8(f12)
    VS8(f13)
    VS8(f14)
    VS8(f15)
    VS8(f16)
    VS8(f17)
    VS5(f18)
    virtual P* s149();
};
extern "C" void fn_802CF2C4(Ov* o, int u, int a, int b, int c)
{
    P* p = o->s149();
    if (!p) return;
    p->sub[0].s1(a, b, 0, 1, 1);
    if (c == -1) return;
    p->sub[1].s1(a, c, 0, 1, 1);
}
