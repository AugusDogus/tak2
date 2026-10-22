#include "port/types.h"
extern "C" const float lbl_80384DD0[];
struct Obj { S32 a; S32 b; F32 c; };
// Ctor: 400000, 400, constant.
extern "C" Obj* fn_802C5638(Obj* o)
{
    o->a = 400000;
    o->b = 400;
    o->c = lbl_80384DD0[0];
    return o;
}
