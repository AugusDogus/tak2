#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802720AC(void* a);
int fn_802720B4(int a, int b, int c, int d, int e);
}
// Runs the base step then forwards the five arguments.
extern "C" int Frustum__TestSphereAndAABBIn(void* a, int b, int c, int d, int e, int f)
{
    fn_802720AC(a);
    return fn_802720B4(b, c, d, e, f);
}
