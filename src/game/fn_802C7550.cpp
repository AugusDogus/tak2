#include "port/types.h"
struct O { char pad[0x10]; unsigned char b10; };
extern "C" int fn_802C7550(O* o)
{
    int r = 1;
    if (!(o->b10 & 2)) r = 0;
    return r;
}
