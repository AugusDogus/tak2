#include "port/types.h"
extern "C" void fn_801C0BA4(void*, void*, int);
// Play sound x on this object.
extern "C" void fn_8008462C(void* o, void* x)
{
    fn_801C0BA4(x, o, 0);
}
