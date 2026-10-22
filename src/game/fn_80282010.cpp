#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern S32 lbl_80406080, lbl_80406084; }
// Stores the two globals.
extern "C" void fn_80282010(int a, int b, int c)
{
    lbl_80406080 = b;
    lbl_80406084 = c;
}
