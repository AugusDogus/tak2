#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; };
struct O { char a[0x84]; GP(N) v84; GP(N) v88; };
extern "C" void BaseMenu__EndSubmenu(O* o)
{
    N* n = o->v84;
    o->v88 = n;
    if (!n) return;
    N* nx = n->next;
    if (!nx) return;
    o->v84 = nx;
}
