#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0xc]; S32 vc; char b[4]; S32 v14; };
extern "C" void fn_802C37D0(O* o, int k)
{
    if (k == 2) {
        o->v14 = -1;
        return;
    }
    o->v14 = o->vc;
}
