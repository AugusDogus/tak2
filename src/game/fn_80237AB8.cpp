#include "port/types.h"
extern "C" { extern S32 lbl_80405758; }
// Tests bit (a*3 + b*9 + n) of the global mask.
extern "C" int Triangle__IsInsideFromEdgeSigns(int n, int a, int b)
{
    int bit = n + a * 3 + b * 9;
    int m = 1 << bit;
    if (lbl_80405758 & m) return 1;
    return 0;
}
