#include "port/types.h"
#include "game/vtab.h"
extern "C" const float lbl_80381E14[];
extern "C" float fabsf(float);
struct W { char d[0x60]; VS8(f0) VS8(f1) VS8(f2) VS6(f3) virtual void s30(int a, float f); };
struct O { char pad[0x20]; GP(W) w; char pad2[0xa4]; S32 c8; F32 cc; };
extern "C" void SfxEnvPlayer__ApplyEnvironment(O* o, int a, float f) {
    if (a != o->c8 || !(__builtin_fabsf(f - o->cc) < lbl_80381E14[0])) {
        o->w->s30(a, f);
        o->c8 = a;
        o->cc = f;
    }
}
