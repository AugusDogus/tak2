#include "port/types.h"
#include "game/vtab.h"
struct W { char d[0x28]; VS1(f0) virtual void s1(); virtual void s2(int a); };
struct O { char pad[0x80]; GP(W) w; S32 v; };
extern "C" int StreamQueue__SetPaused(O* o, int v) {
    if (v == o->v) return v;
    W* w = o->w;
    o->v = v;
    if (w) {
        if (v) w->s2(0);
        else w->s1();
    }
    return o->v;
}
