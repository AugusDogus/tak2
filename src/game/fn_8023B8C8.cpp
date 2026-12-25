#include "port/types.h"
extern "C" { void ts_StartScript(void* w, int d, int a, int b); void ts_Advance(void* w, int d, int one); }
struct E { char pad[0xc]; S32 p0c; };
struct W { char pad[0xf0]; GP(E) t[1]; };
struct O { char pad[0x80]; GP(W) w; char pad2[0x10]; S32 p94; };
extern "C" int CActor_StartAnimation(O* o, int a, int b, int c, int d) {
    ts_StartScript(o->w, d, a, b);
    if (o->p94 && c) {
        W* w = o->w;
        GP(E)* t = (GP(E)*)((char*)w + 0xf0);
        E* e = t[d];
        if (e) if (e->p0c) ts_Advance(w, d, 1);
    }
    return 1;
}
