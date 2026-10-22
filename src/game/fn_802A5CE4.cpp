// ppcdiff-coverage: the uncovered instructions are the walk quirk (n ? n->next : head) fallback, dead inside the loop where n != 0
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
struct N { S32 k; char a[0x10]; GP(N) next; };
extern "C" { extern GP(N) lbl_80405778; }
extern "C" int fn_802A5CE4(int k)
{
    N* h = lbl_80405778;
    for (N* n = h->next; n; n = n ? n->next : h->next)
        if (n->k == k) return 1;
    return 0;
}
