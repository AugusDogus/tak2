#include "port/types.h"
extern "C" {
extern S32 gSurfaces;
int CSurfaceTable_FindType(int g, int a, int b);
void fn_802577F0(void* o, int i);
}
// Looks up the index (clamped to 0) and forwards it.
extern "C" void fn_80248C88(char* o, int a)
{
    int i = CSurfaceTable_FindType(gSurfaces, a, -1);
    if (i < 0) i = 0;
    fn_802577F0(o, i);
}
