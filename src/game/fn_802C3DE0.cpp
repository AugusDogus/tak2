#include "port/types.h"
#include "game/vtab.h"
struct R { F32 a, b, c, d; };
struct Q { char a[8]; F32 x; char b[4]; F32 y; F32 h; };
extern "C" { extern F32 lbl_80384AD0[]; }
extern "C" void fn_802C3DE0(R* o, Q* q)
{
    float k = q->h * lbl_80384AD0[0];
    o->d = q->y + k;
    o->c = q->x + k;
    o->a = q->x - k;
    o->b = q->y - k;
}
