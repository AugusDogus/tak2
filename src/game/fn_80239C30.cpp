#include "port/types.h"
extern "C" void fn_80239C58(void* o, int a, int b);
// Forwards the last two arguments.
extern "C" void fn_80239C30(char* o, int x, int a, int b)
{
    fn_80239C58(o, a, b);
}
