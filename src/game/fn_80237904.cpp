#include "port/types.h"
extern "C" { extern F32 lbl_8037FBC0[]; }
// Balances the two extents (x: [0],[2]; y: [1],[3]) by moving the narrower one outward by half the difference.
extern "C" void fn_80237904(F32* r)
{
    float a = r[2] - r[0];
    float b = r[3] - r[1];
    if (a > b) {
        float d = (a - b) * lbl_8037FBC0[0];
        r[3] = r[3] + d;
        r[1] = r[1] - d;
    } else if (a < b) {
        float d = (b - a) * lbl_8037FBC0[0];
        r[2] = r[2] + d;
        r[0] = r[0] - d;
    }
}
