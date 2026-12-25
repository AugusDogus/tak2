#include "port/types.h"
#include "game/vtab.h"
extern "C" int CSurfaceTable_FindType(void* n, int a, int b);
// Looks up the index in the table at +0x14 (-1 when there is none).
extern "C" int fn_80256B10(char* o, int a)
{
    char* n = PORT_F(char*, o, 0x14);
    int r;
    if (n) r = CSurfaceTable_FindType(n, a, -1);
    else r = -1;
    return r;
}
