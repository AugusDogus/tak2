#include "port/types.h"
extern "C" { int fn_802993EC(void* o); void RenderState__Change(int a, int b); void fn_802B1D28(int a); void fn_802B1D44(int a); }
struct O;
struct P { virtual void v0(); virtual void v1(O* o, int a, float f); };
struct O { char pad0; unsigned char b1; char pad[0x76]; GP(P) p78; };
extern "C" void RenderInstance__DrawModel(O* o, float f, int a) {
    if (!fn_802993EC(o)) {
        if (o->b1 & 2) RenderState__Change(6, 0);
        fn_802B1D28(6);
        o->p78->v1(o, a, f);
        fn_802B1D44(6);
    }
}
