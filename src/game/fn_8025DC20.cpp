#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_80260930(void* o, int a, int b, int c, int d, int e, int f, float, float);
// Forwards with four zero arguments.
extern "C" void fn_8025DC20(char* o, int a, int b, float pf1, float pf2)
{
    fn_80260930(o, a, b, 0, 0, 0, 0, pf1, pf2);
}
