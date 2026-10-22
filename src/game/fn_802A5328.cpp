#include "port/types.h"
#include "game/vtab.h"
struct Sl { char a[0x18]; S32 v18; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" int fn_802A5328(O* o, int i)
{
    Sl* s = o->s[i];
    if (!s) return 0;
    return s->v18;
}
