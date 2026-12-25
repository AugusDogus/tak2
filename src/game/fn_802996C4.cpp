#include "port/types.h"
#include "game/vtab.h"
struct Col { U32 v; };
extern "C" {
Col fn_802998F0(int d, ...);
void fn_80299A9C(int a, float f1, Col x, Col y, int c, float f2, float f3, int d, int e);
}
extern "C" void fn_802996C4(int a, float f1, int b, float f2, float f3, int c, int d)
{
    Col x = fn_802998F0(d);
    fn_80299A9C(a | 0x40, f1, x, x, b, f2, f3, c, d);
}
