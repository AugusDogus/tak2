#include "port/types.h"
extern "C" int fn_8024E848(void* m, int a, int b, int c);
// Forwards to the member at +0x40c with the flag 1.
extern "C" int fn_80200618(char* o, int a, int b)
{
    return fn_8024E848(o + 0x40c, a, b, 1);
}
