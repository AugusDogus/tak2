// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
struct N { GP(N) next; char a[0xe]; U16 k; char b[4]; S32 v18; };
extern "C" {
extern GP(N) lbl_803D6F9C[];
void fn_8029F9D8(int v);
}
extern "C" void fn_8029FA4C(int k)
{
    N* n = lbl_803D6F9C[0];
    while (n) {
        N* c = n;
        n = n->next;
        if (c->k == k) fn_8029F9D8(c->v18);
    }
}
