// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80383BC8[], lbl_80383BCC[], lbl_80383BD0[], lbl_80383BD4[], lbl_80383BE0[], lbl_80383BE4[];
extern char lbl_80406058[4];
float fn_801CDFCC(void* g, float lo, float hi);
}
extern "C" float fn_8029243C(float x, int n)
{
    if (n) {
        float r = fn_801CDFCC(lbl_80406058, lbl_80383BC8[0], lbl_80383BCC[0]);
        if (n == 255) {
            x *= r;
        } else {
            float k = lbl_80383BD0[0];
            if (x >= k) {
                x = x * lbl_80383BD4[0] * (float)n * r + x;
                if (!(x > k)) x = lbl_80383BE0[0];
            } else {
                x = x * lbl_80383BD4[0] * (float)n * r + x;
                if (!(x < k)) x = lbl_80383BE4[0];
            }
        }
    }
    return x;
}
