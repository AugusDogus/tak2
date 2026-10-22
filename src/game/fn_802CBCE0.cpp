#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802C96DC(void* o, int a, int b, int c, int d);
extern "C" void fn_802CBCE0(void* o, int a, int b, int c, int d)
{
    fn_802C96DC(o, a, c, b, d);
}
