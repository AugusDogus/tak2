#include "port/types.h"
#include "game/vtab.h"
struct Col { U32 v; };
extern "C" {
Col fn_802998F0(int d, ...);
void fn_80299A9C(int a, float f1, Col x, Col y, int c, float f2, float f3, int d, int e);
}
extern "C" void fn_80299798(int a, Col p, float f1, int c, int d, int e, float f2, float f3)
{
    Col x = fn_802998F0(e);
    fn_80299A9C(a | 0x40, f1, x, p, c, f2, f3, d, e);
}
