// ppcdiff-run: PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
// 1 up to the distance a2, falling to 0 at a3.
extern "C" float fn_8026B89C(float d, float min, float max)
{
    if (!(d > min)) return 1.0f;
    float t = 1.0f - (d - min) / (max - min);
    if (t < 0.0f) return 0.0f;
    if (t > 1.0f) return 1.0f;
    return t;
}
