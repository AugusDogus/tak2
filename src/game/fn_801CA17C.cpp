#include "port/types.h"
extern "C" {
extern S32 lbl_80405788;
void fn_802605D0(char* g, float f);
}
struct Fx { char pad[0xc]; S32 on; F32 base; F32 cur; };
// Switch the effect off, restoring cur.
extern "C" void fn_801CA17C(Fx* o)
{
    if (o) {
        float k = o->cur;
        o->on = 0;
        fn_802605D0((char*)lbl_80405788 + 0xcc, k);
    }
}
