#include "port/types.h"
struct O { F32 f0, f4, f8, fc; unsigned char b10, b11, b12, b13; S32 i14, i18, i1c, i20, i24, i28; GP(char) vt; };
extern "C" char lbl_80389918[];
extern "C" O* fn_802C68A4(O* o)
{
    o->vt = lbl_80389918;
    o->f0 = 0.0f;
    o->f4 = 0.0f;
    o->f8 = 0.0f;
    o->fc = 0.0f;
    o->b10 = 4;
    o->b12 = 0;
    o->b13 = 0;
    o->i14 = 0;
    o->i18 = 0;
    o->i20 = 0;
    o->i24 = 0;
    o->i28 = 0;
    return o;
}
