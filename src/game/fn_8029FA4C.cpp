#include "port/types.h"
struct N { GP(N) next; char a[0xe]; U16 k; char b[4]; S32 v18; };
extern "C" {
extern GP(N) lbl_803D6F9C[];
int EffectHandle__Release(int v);
}
extern "C" void fn_8029FA4C(int k)
{
    N* n = lbl_803D6F9C[0];
    while (n) {
        N* c = n;
        n = n->next;
        if (c->k == k) EffectHandle__Release(c->v18);
    }
}
