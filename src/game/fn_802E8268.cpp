#include "port/types.h"
struct Range { F32 cur, lo, hi; void Set(float a, float b, float c) { cur = a; lo = b; hi = c; } };
struct O { char a[0xfc]; Range r; char b[0x64]; GP(void) v16c; };
extern "C" {
O* fn_802E84CC(float a, float b, float c, float d, float e, int, int, int, int, int, int, int);
void fn_802E8984(O* o, float f);
}
extern "C" O* fn_802E8268(float x, float a, float b, float c, float d, float e, int pa3, int pa4, int pa5, int pa6, int pa7, int pa8, int pa9)
{
    O* o = fn_802E84CC(a, b, c, d, e, pa3, pa4, pa5, pa6, pa7, pa8, pa9);
    o->r.Set(x, x, x);
    o->v16c = (void*)fn_802E8984;
    fn_802E8984(o, 0.0f);
    return o;
}
