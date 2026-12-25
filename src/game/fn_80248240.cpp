#include "port/types.h"
struct E { char pad[0x14]; S32 f14; };
struct N { char pad[0x40]; GP(E) e; GP(N) next; };
struct H { GP(N) first; };
struct Pr { GP(E) e; U32 c; };
extern "C" { extern S32 lbl_803D525C[]; }
// Finds the group most nodes of the list belong to (not yet stamped this step), stamps and returns it.
extern "C" E* fn_80248240(int unused, H* h)
{
    int g = lbl_803D525C[0];
    unsigned cnt = 0;
    Pr tab[32];
    for (N* n = h->first; n; n = n->next) {
        if (n->e && n->e->f14 != g) {
            unsigned i;
            for (i = 0; i < cnt; i++)
                if (tab[i].e == n->e) break;
            if (i < cnt) {
                tab[i].c++;
            } else if (cnt < 32) {
                tab[cnt].e = n->e;
                tab[cnt].c = 1;
                cnt++;
            }
        }
    }
    if (cnt == 0) return 0;
    unsigned best = 0;
    for (unsigned i = 1; i < cnt; i++)
        if (tab[i].c > tab[best].c) best = i;
    tab[best].e->f14 = g;
    return tab[best].e;
}
