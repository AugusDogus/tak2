#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0xc0]; S32 vc0; };
extern "C" void fn_802CA1D8(O* o);
extern "C" void fn_802CBC38(O* o)
{
    fn_802CA1D8(o);
    o->vc0 = 0;
}
