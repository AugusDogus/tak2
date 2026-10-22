#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=5,a4=7 PPC_POKE=0x92000014=0x92000100,0x92000114=5,0x92000118=7,0x92000128=0x92000200,0x92000214=1,0x92000218=7,0x92000228=0x92000300,0x92000314=7,0x92000318=5,0x92000328=0x92000400,0x92000414=5,0x92000418=7,0x92000428=0   // 4-node list (+0x28 next): match, other, swapped pair, match
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a3=0
struct Nd { char pad[0x14]; S32 k1, k2; char pad2[0xc]; GP(Nd) next; GP(Nd) chain; };   // next +0x28, chain +0x2c
struct H { char pad[0x14]; GP(Nd) first; };
extern "C" Nd* fn_802538AC(int unused, H* h, int a, int b)
{
    GP(Nd) first = 0;          // a guest pointer cell: `link` writes 4-byte cells into it
    GP(Nd)* link = &first;
    for (Nd* n = h->first; n; n = n->next) {
        if (n->k1 == a && n->k2 == b) {
            n->chain = 0;
            *link = n;
            link = &n->chain;
        }
    }
    return first;
}
