#include "port/types.h"
extern "C" { void fn_802A590C(void* w, int d, int a, int b); void fn_802A5A0C(void* w, int d, int one); }
struct E { char pad[0xc]; S32 p0c; };
struct W { char pad[0xf0]; GP(E) t[1]; };
struct O { char pad[0x80]; GP(W) w; char pad2[0x10]; S32 p94; };
extern "C" int fn_8023B8C8(O* o, int a, int b, int c, int d) {
    fn_802A590C(o->w, d, a, b);
    if (o->p94 && c) {
        W* w = o->w;
        GP(E)* t = (GP(E)*)((char*)w + 0xf0);
        E* e = t[d];
        if (e) if (e->p0c) fn_802A5A0C(w, d, 1);
    }
    return 1;
}
