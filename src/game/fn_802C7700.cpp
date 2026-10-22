// ppcdiff-run: PPC_ARGS=a1=1
#include "port/types.h"
#include "game/vtab.h"
struct O { F32 f0; char a[0x2c]; GP(U32) p30; };
extern "C" void fn_802C7570(O* o);
extern "C" void fn_802C7700(O* o)
{
    fn_802C7570(o);
    U32* p = o->p30;
    if (p) *p = (unsigned)o->f0;
}
