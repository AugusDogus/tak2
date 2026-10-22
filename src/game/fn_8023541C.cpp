#include "port/types.h"
struct E { char pad[4]; S32 f4, f8, fc; };
struct P { GP(char) arr; char pad[8]; S32 fc; S32 f10; };
struct X { GP(P) owner; S32 f4, f8, fc; virtual ~X(); };
struct H { S32 a0, a4; GP(X) x; };
struct O { char pad[0x4c]; H h; };
extern "C" int fn_8023541C(O* o) {
    H* h = &o->h;
    X* n = h->x;
    if (n) {
        if (n->owner) {
            n->~X();
            P* ow = n->owner;
            if (n->fc == ow->fc) {
                int nx = n->f4;
                ow->f10 = nx;
                if (nx == -1) ow->fc = 0;
                else {
                    E* e = (E*)(ow->arr + nx);
                    int v = e->fc;
                    ow->fc = v;
                    e->f8 = v;
                }
            } else {
                E* e = (E*)(ow->arr + n->f8);
                e->f4 = n->f4;
                int nx = n->f4;
                if (nx != -1) {
                    E* e2 = (E*)(ow->arr + nx);
                    e2->f8 = n->f8;
                }
            }
        } else {
            delete n;
        }
    }
    h->x = 0;
    return 1;
}
