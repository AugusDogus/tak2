#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0xc0]; S32 vc0; };
extern "C" void fn_802CB6EC(O* o);
extern "C" void fn_802CBC6C(O* o)
{
    fn_802CB6EC(o);
    o->vc0 = 0;
}
