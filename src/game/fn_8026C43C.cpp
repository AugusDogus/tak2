#include "port/types.h"
struct N { S32 id; GP(N) next; };
struct E { S32 f0; S32 mask; S32 f8; GP(N) list; };
struct G { char pad[8]; GP(E) e[32]; };
// Finds the slot (value at +4) that has an item with the given id.
extern "C" int fn_8026C43C(G* g, int id)
{
    if (id) {
        for (int i = 0; i < 32; i++) {
            if (g->e[i]) {
                for (N* n = g->e[i]->list; n; n = n->next) {
                    if (id == n->id) return g->e[i]->mask;
                }
            }
        }
    }
    return 0;
}
