// ppcdiff-coverage: the uncovered instructions are the walk quirk (n ? n->next : head) fallback, dead inside the loop where n != 0
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
struct Ob { char a[0x108]; S32 v108; };
struct N { GP(Ob) o; char a[0x10]; GP(N) next; };
extern "C" { extern GP(N) lbl_80405778; }
extern "C" Ob* fn_802A5D44(int k)
{
    N* h = lbl_80405778;
    for (N* n = h->next; n; n = n ? n->next : h->next) {
        Ob* o = n->o;
        if (o->v108 == k) return o;
    }
    return 0;
}
