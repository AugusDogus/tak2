// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80383BE8[], lbl_80383BEC[], lbl_80383BF8[];
extern char lbl_80406058[4];
float fn_801CDFCC(void* g, float lo, float hi);
}
extern "C" int fn_80292544(int base, int n)
{
    if (n) {
        float r = fn_801CDFCC(lbl_80406058, lbl_80383BE8[0], lbl_80383BEC[0]);
        if (n == 255) {
            base = (int)((float)base * r);
        } else {
            base += (int)((float)base * lbl_80383BF8[0] * (float)n * r);
            if (base < 0) base = 0;
        }
    }
    return base;
}
