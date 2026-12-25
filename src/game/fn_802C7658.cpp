#include "port/types.h"
#include "game/vtab.h"
struct O { F32 f0; char a[0x2c]; GP(unsigned char) p30; };
extern "C" void fn_802C7570(O* o);
extern "C" void UiByteAnimator__Apply(O* o)
{
    fn_802C7570(o);
    unsigned char* p = o->p30;
    if (p) *p = (int)o->f0;
}
