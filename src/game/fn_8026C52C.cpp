#include "port/types.h"
#include "game/vtab.h"
struct V3 { F32 x, y, z; };
extern "C" float lbl_80382C04[];
struct X {
    S32 f0;
    char pad[0x10];
    VS5(a)
    virtual float Test(V3 v);
};
struct N { GP(X) p; GP(N) next; };
struct E { S32 pad; S32 mask; S32 pad2; GP(N) list; };
struct G { char pad[8]; GP(E) e[32]; };
extern "C" X* PathManager__FindNearestPath(G* g, V3* v, int m) {
    float best = lbl_80382C04[0];
    X* res = 0;
    for (int i = 0; i < 32; i++) {
        E* e = g->e[i];
        if (e && (m & e->mask)) {
            for (N* n = e->list; n; n = n->next) {
                if (n->p->f0 == 0) {
                    float r = n->p->Test(*v);
                    if (r < best) { res = n->p; best = r; }
                }
            }
        }
    }
    return res;
}
