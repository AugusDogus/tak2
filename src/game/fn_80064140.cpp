#include "port/types.h"
struct Meter { S32 db; F32 x, y, w, h, u0, u1, scaleX, scaleY; S32 f24; F32 f28, f2c; S32 f30, f34, f38; };
// Constructor of the parameter block: sizes 128 x 32, texture span 0.0859375..0.9140625, scale 1,
// the rest 0 (owns its literals).
extern "C" Meter* fn_80064140(Meter* o)
{
    o->x = 0.0f;
    o->y = 0.0f;
    o->w = 128.0f;
    o->h = 32.0f;
    o->scaleX = 1.0f;
    o->scaleY = 1.0f;
    o->u0 = 0.0859375f;
    o->u1 = 0.9140625f;
    o->f24 = 0;
    o->f28 = 0.0f;
    o->f2c = 0.0f;
    o->f30 = 0;
    o->f34 = 0;
    o->f38 = 0;
    return o;
}
