#include "port/types.h"
extern "C" { extern char lbl_803814E0[]; }
struct N;
struct P { char pad[0x84]; GP(N) n84; };
struct N { GP(P) o0; GP(N) n4; GP(N) n8; GP(N) nc; GP(N) n10; GP(N) n14; GP(char) vt; };
extern "C" void fn_8023E514(N* o, int a) {
    o->vt = lbl_803814E0;
    if (o->n4) o->n4->n8 = o->n8;
    else o->o0->n84 = o->n8;
    if (o->n8) o->n8->n4 = o->n4;
    if (o->n10) o->n10->n14 = o->n14;
    else o->nc->o0 = (P*)o->n14;
    if (o->n14) o->n14->n10 = o->n10;
    if (a & 1) delete o;
}
