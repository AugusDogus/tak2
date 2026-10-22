#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802998F0(S32* o, int d, ...);   // out a1=1 (returns a one-word struct through o)
void fn_80299A9C(int a, S32* x, S32* y, int c, int d, int e, float f1, float f2, float f3);   // in a2=1 a3=1
}
extern "C" void fn_80299798(int a, S32* p, int c, int d, int e, float f1, float f2, float f3)
{
    int x = *p;
    int t;
    fn_802998F0(&t, e);
    int y = t;
    fn_80299A9C(a | 0x40, &y, &x, c, d, e, f1, f2, f3);
}
