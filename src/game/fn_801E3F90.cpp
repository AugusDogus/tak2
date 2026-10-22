#include "port/types.h"
extern "C" {
int fn_801E3F88(void* o);
int fn_8020B700(void* o);
int fn_801FF768(void* p);
}
// Sums the sizes of the parts: base, 0x50 when the buffer at +0x4d8 exists, and the member at +0x40c when it has data.
extern "C" int fn_801E3F90(char* o)
{
    int n = fn_801E3F88(o);
    n += fn_8020B700(o);
    if (PORT_F(S32, o, 0x4d8)) n += 0x50;
    char* p = o + 0x40c;
    if (PORT_F(S32, p, 4)) n += fn_801FF768(p);
    return n;
}
