#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x19c]; S32 v19c; };
extern "C" void fn_802C82B4(O* o)
{
    o->v19c = o->v19c ^ 1;
}
