#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
struct P {
    char pad[0x20]; S32 c20, c24;
    float A() { return c20 ? 1.0f : 0.0f; }
    float B() { return c24 ? 1.0f : 0.0f; }
};
struct O { char pad[8]; GP(P) p8; char pad2[0x2c]; F32 f38, f3c; };
extern "C" int fn_802628EC(P* p, float a, float b);
extern "C" void fn_80268B6C(O* o) {
    if (o->p8) {
        if (__builtin_fabsf(o->p8->A() - o->f38) >= 1e-07f || __builtin_fabsf(o->p8->B() - o->f3c) >= 1e-07f)
            fn_802628EC(o->p8, o->f38, o->f3c);
    }
}
