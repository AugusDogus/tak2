#include "port/types.h"
extern "C" { int fn_802BEF4C(void* o); void fn_802BF5E4(int a, int b, void* c, int d); void* memset(void*, int, unsigned int); }
struct B { S32 k; char pad[0xc]; S16 s10, s12; char pad2[0x34]; };
struct O { char pad[4]; S16 s4, s6, s8, sa, sc, se, s10, s12; };
extern "C" void TextureMgr__InitRenderTargetSlot(O* o, int u1, int u2, int u3, int c, int d, int e) {
    int r = fn_802BEF4C(o);
    o->s12 = e;
    o->sa = e;
    o->se = c;
    o->s10 = d;
    o->s6 = c;
    o->s8 = d;
    o->sc = r;
    o->s4 = r;
    B b;
    memset(&b, 0, 0x48);
    b.s10 = c;
    b.s12 = d;
    b.k = 2;
    fn_802BF5E4((unsigned short)o->sc, 0, &b, 1);
}
