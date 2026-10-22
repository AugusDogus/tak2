#include "port/types.h"
#include "game/vtab.h"
struct B { char a[0xd4]; F32 fd4, fd8, fdc; };
extern "C" void fn_802E1DCC(void* o, float a, float b, float c);
extern "C" int fn_802DF510(int u, void* o, B* b)
{
    fn_802E1DCC(o, b->fd4, b->fd8, b->fdc);
    return 1;
}
