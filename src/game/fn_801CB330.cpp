#include "port/types.h"
extern "C" int Asset__LoadWorldDatabase(void* o, int z, int a, int b);
// Forwards with a default for the last argument taken from +0xc.
extern "C" int fn_801CB330(char* o, int a, int b)
{
    int d = b;
    if (!d) d = PORT_F(S32, o, 0xc);
    return Asset__LoadWorldDatabase(o, 0, a, d);
}
