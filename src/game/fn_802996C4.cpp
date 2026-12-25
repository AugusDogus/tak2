#include "port/types.h"
#include "game/vtab.h"
struct Col { U32 v; };
extern "C" {
Col fn_802998F0(int d, ...);
void fn_80299A9C(int a, Col x, Col y, float f1, int c, float f2, float f3, int d, int e);
}
extern "C" void fn_802996C4(int a, float f1, int b, int c, float f2, float f3, int d)
{
    Col x = fn_802998F0(d);
    fn_80299A9C(a | 0x40, x, x, f1, b, f2, f3, c, d);
}
