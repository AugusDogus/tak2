#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80383824[], lbl_80383828[];
extern F32 lbl_80406F8C;
float fn_8018CF54(float x);
float fn_8018BDD4(float x);
}
// Arc of the clamped root of the argument, in degrees.
extern "C" float fn_80280E90(float f)
{
    float s = fn_8018CF54(f);
    if (s < lbl_80383824[0]) s = lbl_80383824[0];
    if (s > lbl_80383828[0]) s = lbl_80383828[0];
    return fn_8018BDD4(s) * lbl_80406F8C;
}
