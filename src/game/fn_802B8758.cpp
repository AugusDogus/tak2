#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0x36]; S16 h36; char b[4]; S16 h3c; };
extern "C" { extern S lbl_803DAE68; }
extern "C" void fn_802B8758(short v)
{
    S* s = &lbl_803DAE68;
    s->h3c = 1;
    s->h36 = v;
}
