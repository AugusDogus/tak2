#include "port/types.h"
struct Box { char pad[0x19c]; };
struct O { char pad[0x2c]; F32 w, h; char pad34[0x168]; Box a, b, c, d; S32 total, first, pos, shown; };
extern "C" {
void fn_802D3130(void*, float, float);
void CMenuItem_SetPos(void*, float, float);
}
// Lay out the four parts of the scroll bar.
extern "C" void fn_802C8800(O* o)
{
    float w = o->w;
    float len = o->h - (w + w);
    float n = o->total - o->first + o->shown;
    float unit = (len - w * 0.25f) / n;
    float thumb = unit * o->shown;
    fn_802D3130(&o->a, w, len);
    CMenuItem_SetPos(&o->a, 0.0f, w);
    fn_802D3130(&o->b, o->w, w);
    CMenuItem_SetPos(&o->b, 0.0f, 0.0f);
    fn_802D3130(&o->c, o->w, w);
    CMenuItem_SetPos(&o->c, 0.0f, o->h - w);
    fn_802D3130(&o->d, o->w * 0.75f, thumb);
    CMenuItem_SetPos(&o->d, o->w * 0.125f, unit * (float)o->pos + o->w * 0.125f);
}
