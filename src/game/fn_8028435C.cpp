#include "port/types.h"
extern "C" { char* fn_801BBBB8(void* l); void SList__PushFront(void* l, void* n); extern char lbl_803D61E8[]; }
struct Slot { U16 idx, gen; char pad[0x34]; U16 h38; char pad2[0x16]; };
struct G { S32 c0; S32 pad4; S32 pad8; char list[12]; GP(Slot) base18; U16 h1c; };
extern "C" Slot* fn_8028435C(void) {
    G* g = (G*)lbl_803D61E8;
    if (!g->c0) return 0;
    Slot* s = (Slot*)fn_801BBBB8(g);
    s->idx = s - g->base18;
    unsigned short t = g->h1c;
    g->h1c = t + 1;
    s->gen = t;
    if (*(S32*)s == 0) {
        t = g->h1c;
        g->h1c = t + 1;
        s->gen = t;
    }
    SList__PushFront(g->list, s);
    s->h38 = 0;
    return s;
}
