#include "port/types.h"
struct Range { F32 cur, lo, hi; void Set(float a, float b, float c) { cur = a; lo = b; hi = c; } };
struct O { char a[0xfc]; Range r; char b[0x64]; GP(void) v16c; };
extern "C" {
O* fn_802E84CC(int, int, int, int, float a, int, float b, int, float c, int, float d, float e);
void fn_802E8984(O* o, float f);
}
extern "C" O* fn_802E8268(int pa3, int pa4, int pa5, int pa6, int pa7, int pa8, int pa9, float x, float a, float b, float c, float d, float e)
{
    O* o = fn_802E84CC(pa3, pa4, pa5, pa6, a, pa7, b, pa8, c, pa9, d, e);
    o->r.Set(x, x, x);
    o->v16c = (void*)fn_802E8984;
    fn_802E8984(o, 0.0f);
    return o;
}
