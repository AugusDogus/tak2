#include "port/types.h"
#include "game/vtab.h"
struct Nd { char d[2]; U16 fl; char e[0x80]; GP(Nd) next; };
struct G { char a[0xc]; GP(Nd) head; char b[0x1c]; GP(GP(Nd)) tbl; S32 cnt; };
extern "C" {
extern G lbl_803D6EAC;
extern S32 lbl_803D6EDC[];
}
extern "C" int fn_80289EA8(int a, unsigned mask)
{
    G* g = &lbl_803D6EAC;
    g->cnt = 0;
    G* q = g;
    Nd* n = g->head;
    if (n) do {
        Nd* c = n;
        unsigned short h = c->fl;
        n = n->next;
        if (h & 0x200) {
            if (h & mask) {
                q->tbl[q->cnt++] = c;
            }
        }
    } while (n);
    return lbl_803D6EDC[0];
}
