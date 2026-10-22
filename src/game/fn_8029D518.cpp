#include "port/types.h"
#include "game/vtab.h"
struct V4 { F32 x, y, z, w; };
extern "C" { extern V4 lbl_803A9074; }
extern "C" void fn_8029D518(float a, float b, float c, float d)
{
    lbl_803A9074.x = a;
    lbl_803A9074.y = b;
    lbl_803A9074.z = c;
    lbl_803A9074.w = d;
}
