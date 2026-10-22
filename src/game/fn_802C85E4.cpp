#include "port/types.h"
#include "game/vtab.h"
struct W {
    char pad[0x198];
    VS8(a) VS7(b)
    virtual void S15(float, float);
    VS3(c)
    virtual void S19(float, float);
    VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS7(n)
    virtual void S108();
};
extern "C" void fn_802D24E4(char*, int, int, int, int, int);
extern "C" void fn_802C85E4(W* w, int a, int c, int d, int e, float f1, float f2, float f3, float f4, int f) {
    fn_802D24E4((char*)w + 0x19c, a, f, 0, 1, 1);
    fn_802D24E4((char*)w + 0x338, a, d, 0, 1, 1);
    fn_802D24E4((char*)w + 0x4d4, a, e, 0, 1, 1);
    fn_802D24E4((char*)w + 0x670, a, c, 0, 1, 1);
    w->S19(f1, f2);
    w->S15(f3, f4);
    w->S108();
}
