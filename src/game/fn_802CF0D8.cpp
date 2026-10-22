#include "port/types.h"
struct O { char pad[0xaaf8]; S32 a; S32 b; };
extern "C" void fn_802CF0D8(O* o, int a, int b)
{
    o->a = a;
    o->b = b;
}
