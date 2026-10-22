#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_8026F798(void* o, int a, int b, int c, int d, int e, int f);
// Forwards with the flag 1.
extern "C" void fn_8026F898(char* o, int a, int b, int c, int d, int e)
{
    fn_8026F798(o, a, b, c, d, e, 1);
}
