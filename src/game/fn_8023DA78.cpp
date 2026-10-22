#include "port/types.h"
#include "game/vtab.h"
extern "C" { void fn_8026410C(void* w, int r, int b); void fn_802649BC(void* w, int r); void fn_80264590(void* w, int r); }
struct W { char d[0x3c]; VS1(f0) virtual int s1(); };
struct O { S32 pad; GP(W) w; };
extern "C" void fn_8023DA78(O* o, int u, int b) {
    int r = o->w->s1();
    fn_8026410C(o->w, r, b);
    fn_802649BC(o->w, r);
    fn_80264590(o->w, r);
}
