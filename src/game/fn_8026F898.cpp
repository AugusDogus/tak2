#include "port/types.h"
#include "game/vtab.h"
extern "C" void Instance__StartAnimation(void* o, int a, int b, int c, int d, int e, int f);
// Forwards with the flag 1.
extern "C" void fn_8026F898(char* o, int a, int b, int c, int d, int e)
{
    Instance__StartAnimation(o, a, b, c, d, e, 1);
}
