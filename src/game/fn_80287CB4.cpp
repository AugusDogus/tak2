#include "port/types.h"
extern "C" { char* fn_801BBBB8(void* l); void fn_801BBC00(void* l, void* n); extern char lbl_803D6EAC[]; }
struct Slot { U16 a2, h2, idx, gen, h8; char pad[0x7e]; };
struct G { S32 c0; S32 pad4; S32 pad8; char list[12]; GP(Slot) base18; U16 h1c; };
#define g ((G*)lbl_803D6EAC)
extern "C" Slot* fn_80287CB4(unsigned short v) {
    Slot* s = (Slot*)fn_801BBBB8(lbl_803D6EAC);
    if (!s) return 0;
    s->idx = s - g->base18;
    unsigned short t = g->h1c;
    g->h1c = t + 1;
    s->gen = t;
    if (*(S32*)&s->idx == 0) {
        t = g->h1c;
        g->h1c = t + 1;
        s->gen = t;
    }
    fn_801BBC00(g->list, s);
    s->h8 = v;
    s->h2 = 0x200;
    return s;
}
