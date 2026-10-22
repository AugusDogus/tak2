#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x248]; F32 f248, f24c, f250; };
extern "C" { extern F32 lbl_8038A294[]; }
extern "C" void fn_802EEB94(O* o, float a, float b, float c)
{
    float d = a - b;
    float k = lbl_8038A294[0];
    float b2 = b * b;
    o->f250 = c;
    float q = k / d;
    o->f24c = b2;
    o->f248 = q * q;
}
