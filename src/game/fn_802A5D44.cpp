// ppcdiff-coverage: the uncovered instructions are the walk quirk (n ? n->next : head) fallback, dead inside the loop where n != 0
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
struct Ob { char a[0x108]; S32 v108; };
struct N { GP(Ob) o; char a[0x10]; GP(N) next; };
struct Mgr {
    char a[0x14]; GP(N) first;
    N* Next(N* n) { if (n) return n->next; return first; }
};
extern "C" { extern GP(Mgr) lbl_80405778; }
extern "C" Ob* fn_802A5D44(int k)
{
    for (N* n = lbl_80405778->Next(0); n; n = lbl_80405778->Next(n)) { if (n->o->v108 == k) return n->o; } return 0; }
