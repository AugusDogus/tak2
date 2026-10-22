#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_8029FF64(int p);
int fn_8029FFA4(int p);
void fn_802A0210(int o, float a, float b, float c, float d);
}
extern "C" void fn_802A0274(int o, int p, float a, float b, float c, float d)
{
    float x = (float)fn_8029FF64(p) * c;
    float y = (float)fn_8029FFA4(p) * d;
    fn_802A0210(o, a, b, x, y);
}
