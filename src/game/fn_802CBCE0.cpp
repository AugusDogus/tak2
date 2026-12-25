#include "port/types.h"
#include "game/vtab.h"
extern "C" int BaseMenu__AddCallbackItem(void* o, int a, int b, int c, int d);
extern "C" void fn_802CBCE0(void* o, int a, int b, int c, int d)
{
    BaseMenu__AddCallbackItem(o, a, c, b, d);
}
