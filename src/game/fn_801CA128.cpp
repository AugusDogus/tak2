#include "port/types.h"
extern "C" {
extern S32 lbl_80405788;
float fn_801CA0F4(float x);
void fn_802605D0(char* g, float f);
}
struct Fx { char pad[0xc]; S32 on; F32 base; F32 cur; };
// Switch the effect on: cur = global default, then apply base scaled by the time factor.
extern "C" void fn_801CA128(Fx* o)
{
    if (o) {
        char* g = (char*)lbl_80405788 + 0xcc;
        o->on = 1;
        o->cur = PORT_F(F32, g, 0x48);
        fn_802605D0(g, fn_801CA0F4(o->base));
    }
}
