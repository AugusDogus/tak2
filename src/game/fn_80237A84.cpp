#include "port/types.h"
extern "C" { extern F32 lbl_8037FF40[], lbl_8037FF44[]; }
// Classifies the value: 0 below the first limit, 2 above the second, else 1.
extern "C" int fn_80237A84(float f)
{
    if (f < lbl_8037FF40[0]) return 0;
    if (f > lbl_8037FF44[0]) return 2;
    return 1;
}
