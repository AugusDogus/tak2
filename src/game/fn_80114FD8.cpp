#include "port/types.h"
#include "game/vtab.h"
// Virtual method of the owner: forwards to virtual slot 19 (vtable +0xa0) of the component at +0x408 (vptr at +4).
// The original touches no argument register, so every argument the caller passed in r4-r8 and f1-f8 (r9 is the scratch register of the vtable load, so r9/r10 carry none) reaches the component's
// method unchanged; the arity of that method is unknown here, so all of them are declared and passed through (same code).
struct V { char pad[4]; VS8(a) VS8(b) VS3(c) virtual void v19(S32, S32, S32, S32, S32, float, float, float, float, float, float, float, float); };
extern "C" void fn_80114FD8(char* p, S32 pa4, S32 pa5, S32 pa6, S32 pa7, S32 pa8,
                            float pf1, float pf2, float pf3, float pf4, float pf5, float pf6, float pf7, float pf8)
{
    PORT_F(GP(V), p, 0x408)->v19(pa4, pa5, pa6, pa7, pa8, pf1, pf2, pf3, pf4, pf5, pf6, pf7, pf8);
}
