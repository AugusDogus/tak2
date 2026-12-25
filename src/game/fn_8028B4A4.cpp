#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern F32 lbl_80383AA8[]; }
extern "C" void SceneLights__ClampColor(F32* p)
{
    float k = lbl_80383AA8[0];
    if (p[0] > k) p[0] = k;
    if (p[1] > k) p[1] = k;
    if (p[2] > k) p[2] = k;
}
