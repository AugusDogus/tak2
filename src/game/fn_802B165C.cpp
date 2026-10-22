#include "port/types.h"
#include "game/vtab.h"
struct P { char a[4]; GP(char) v4; };
struct O { char a[4]; GP(P) p; };
extern "C" char* fn_802B165C(O* o, int i)
{
    return o->p->v4 + i * 0x1c;
}
