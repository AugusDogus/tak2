#include "port/types.h"
extern "C" { char* fn_801BBBB8(void* l); void SList__PushFront(void* l, void* n); void AABB__SetEmpty(void* p); extern char lbl_803D7078[]; }
struct Slot { U16 idx, gen; char pad[4]; U16 h8; char pad1[2]; S32 c0c; S32 c10; char pad2[0xc]; S32 c20, c24, c28; char pad3[0x18]; S32 c44, c48; char pad4[0x40]; };
struct G { S32 c0; S32 pad4; S32 pad8; char list[12]; GP(Slot) base18; U16 h1c; };
static inline int Inline1(G* g, Slot* s) { unsigned short t = g->h1c; g->h1c = t + 1; s->gen = t; if (*(S32*)s == 0) {
        t = g->h1c;
        g->h1c = t + 1;
        s->gen = t;
    } SList__PushFront(g->list, s); int z = 0; s->h8 = 0; return z; }
extern "C" Slot* fn_802A0A78(void) {
    G* g = (G*)lbl_803D7078;
    if (!g->c0) return 0;
    Slot* s = (Slot*)fn_801BBBB8(g);
    s->idx = s - g->base18;
    int z = Inline1(g, s);
    
    s->c48 = z;
    s->c44 = z;
    s->c10 = z;
    s->c20 = z;
    s->c24 = z; s->c28 = z;
    AABB__SetEmpty((char*)s + 0x4c);
    return s;
}
