#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_803D6270[];
extern F32 lbl_803D626C[];
}
extern "C" void fn_8028ACEC(S32* a, F32* b)
{
    if (a) *a = lbl_803D6270[0];
    if (b) *b = lbl_803D626C[0];
}
