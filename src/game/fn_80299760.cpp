#include "port/types.h"
struct Col { U32 v; };
extern "C" {
void fn_80299A9C(int a, Col x, Col y, int c, int d, int e, float f1, float f2, float f3);
}
extern "C" void fn_80299760(int a, Col p, Col q, float f1, int c, int d, int e, float f2, float f3)
{
    fn_80299A9C(a, p, q, c, d, e, f1, f2, f3);
}
