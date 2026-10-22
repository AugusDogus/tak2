#include "port/types.h"
#include "game/vtab.h"
extern "C" float fn_802B20FC(float v, float lo, float hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
