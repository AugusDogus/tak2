#include "port/types.h"
struct O { char pad[0x16c]; S32 a; S32 pad1; S32 b; };
extern "C" int fn_802D21D4(O* o)
{
    return !o->a && !o->b;
}
