#include "port/types.h"
#include "game/vtab.h"
// Virtual method of the owner: 0 when v is its own id (+0x28); else the component at +0x408 answers (virtual slot 14, vtable
// +0x78), falling back to the owner's +0x190 block. The original leaves r4 (v) and r5-r8 / f1-f8 untouched for the component
// call (r9 is scratch), so they are passed through: the component method's arity is unknown here (same code either way).
struct V { char pad[4]; VS8(a) VS6(b) virtual char* Answer(int, S32, S32, S32, S32, float, float, float, float, float, float, float, float); };
extern "C" char* fn_80113E44(char* p, int v, S32 pa5, S32 pa6, S32 pa7, S32 pa8,
                             float pf1, float pf2, float pf3, float pf4, float pf5, float pf6, float pf7, float pf8)
{
    if (v == PORT_F(S32, p, 0x28)) return 0;
    char* r = PORT_F(GP(V), p, 0x408)->Answer(v, pa5, pa6, pa7, pa8, pf1, pf2, pf3, pf4, pf5, pf6, pf7, pf8);
    if (!r) r = p + 0x190;
    return r;
}
