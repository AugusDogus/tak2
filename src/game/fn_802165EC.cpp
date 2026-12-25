#include "port/types.h"
#include "math/vec.h"
struct Cam;
extern "C" {
extern char lbl_8037F4F8[];
extern S32 lbl_80405730;
int CTextItem_ctor(Cam* p);
void fn_802D8A88(Cam* p, float f);
void CMenuItem_SetPos(Cam* p, float a, float b);
}
struct Cam { char d[0x1ec]; };
struct O {
    S32 f0, f4, f8; GP(char) vt; S32 id; Vec3f v; F32 f20, f24, f28, f2c;
    Cam a, b; S32 f408;
};
// Constructor: zeroes the header, takes the next id, sets the float defaults and configures the two members.
extern "C" O* fn_802165EC(O* o)
{
    o->f0 = 0;
    o->f4 = 0;
    o->f8 = 0;
    o->vt = lbl_8037F4F8;
    CTextItem_ctor(&o->a);
    CTextItem_ctor(&o->b);
    o->id = lbl_80405730++;
    o->f20 = 0.0f;
    o->f24 = 0.0f;
    o->f28 = 60.0f;
    o->f2c = 120.0f;
    o->v.Set(0.0f, 0.0f, 0.0f);
    fn_802D8A88(&o->a, 25.0f);
    CMenuItem_SetPos(&o->a, 10.0f, 320.0f);
    fn_802D8A88(&o->b, 25.0f);
    CMenuItem_SetPos(&o->b, 10.0f, 295.0f);
    o->f408 = 0;
    return o;
}
