#include "port/types.h"
// Returns the base size (0x118 with the helper at +0x584, else 0x74) rounded up to a multiple of 16.
extern "C" int fn_801F989C(char* o)
{
    int v = 0x74;
    if (PORT_F(S32, o, 0x584)) v = 0x118;
    return v + (((v ^ 15) + 1) & 15);
}
