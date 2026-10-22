#include "port/types.h"
struct E { char pad[0x14]; S32 f14; };
struct N { char pad[0x40]; GP(E) e; GP(N) next; };
struct H { GP(N) first; };
struct Pr { GP(E) e; U32 c; };
extern "C" {
extern S32 lbl_803D525C[];
}
extern "C" E* fn_80248240(int unused, H* h)
{
    int g = lbl_803D525C[0];
    unsigned cnt = 0;
    Pr tab[32];
    for (N* n = h->first; n; n = n->next) {
        E* e = n->e;
        if (e && e->f14 != g) {
            unsigned i = 0;
            if (i < cnt) {
                if (tab[0].e != e) {
                    Pr* p = tab;
                    do {
                        i++;
                        if (i >= cnt)
                            break;
                        p++;
                    } while (p->e != e);
                    if (i >= cnt)
                        goto add;
                }
                if (i < cnt) {
                    tab[i].c++;
                    continue;
                }
            }
        add:
            if (cnt <= 0x1f) {
                tab[cnt].e = e;
                cnt++;
                tab[cnt - 1].c = 1;
            }
        }
    }
    if (cnt == 0)
        return 0;
    unsigned best = 0;
    for (unsigned i = 1; i < cnt; i++)
        if (tab[i].c > tab[best].c)
            best = i;
    tab[best].e->f14 = g;
    return tab[best].e;
}
