#include "port/types.h"
struct Col { U32 v; };
extern "C" {
void fn_80299A9C(int a, float f1, Col x, Col y, int c, float f2, float f3, int d, int e);
}
extern "C" void fn_80299760(int a, Col p, Col q, float f1, int c, int d, int e, float f2, float f3)
{
    fn_80299A9C(a, f1, p, q, c, f2, f3, d, e);
}
