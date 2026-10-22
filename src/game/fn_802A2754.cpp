#include "port/types.h"
#include "game/vtab.h"
struct O { char a[8]; U32 fl; };
extern "C" { void fn_802A2784(O* o); }
extern "C" void fn_802A2754(O* o)
{
    o->fl = o->fl & ~8;
    fn_802A2784(o);
}
