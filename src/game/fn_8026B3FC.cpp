#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80381F94[];
float fn_8026B338(float f);
}
// Scales the result of fn_8026B338 and truncates to an integer.
extern "C" int fn_8026B3FC(float f)
{
    return (int)(fn_8026B338(f) * lbl_80381F94[0]);
}
