#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern S32 lbl_803D6EE0[]; }
// The global pointer (0 when none).
extern "C" int fn_8028A868(void)
{
    int r = lbl_803D6EE0[0];
    if (r) return r;
    return 0;
}
