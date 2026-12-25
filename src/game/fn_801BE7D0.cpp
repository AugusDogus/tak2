#include "port/types.h"
extern "C" {
void fn_801BF34C(void*, S32*);
void fn_802B5C64(void*, void*, float, S32*);
}
extern "C" void DebugDraw__Cylinder(void* a, void* b, void* c, float v)
{
    int t[2];
    fn_801BF34C(c, t);
    fn_802B5C64(a, b, v, t);
}
