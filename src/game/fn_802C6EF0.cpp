#include "port/types.h"
#include "game/vtab.h"
struct N { char a[4]; GP(N) next; F32 f8; };
struct O { char a[0x14]; GP(N) v14; GP(N) v18; char b[4]; GP(N) v20; };
extern "C" void fn_802C6854(N* n, int k);
extern "C" void fn_802C6EF0(O* o, float f)
{
    N* n;
    for (n = o->v20; n; n = n->next) {
        if (n->f8 != f) continue;
        if (o->v20 == n) o->v20 = n->next;
        if (o->v14 == n) o->v14 = o->v20;
        if (o->v18 == n) o->v18 = o->v20;
        fn_802C6854(n, 3);
        break;
    }
}
