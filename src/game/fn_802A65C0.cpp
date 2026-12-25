#include "port/types.h"
#include "game/vtab.h"
struct Sl { char a[6]; S8 b6; S8 b7; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" int AnimScript__GetPostRestoreEntryPoint(O* o, int i)
{
    Sl* s = o->s[i];
    if (s) return s->b7;
    return -1;
}
