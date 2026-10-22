#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_80299A9C(int a, S32* x, S32* y, int c, int d, int e, float f1, float f2, float f3);
}
extern "C" void fn_80299760(int a, S32* p, S32* q, int c, int d, int e, float f1, float f2, float f3)
{
    int x = *p;
    int y = *q;
    fn_80299A9C(a, &x, &y, c, d, e, f1, f2, f3);
}
