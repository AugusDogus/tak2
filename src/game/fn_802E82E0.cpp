#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0xfc]; F32 ffc, f100, f104; char b[0x64]; GP(void) v16c; };
extern "C" {
extern F32 lbl_8038A15C[];
O* fn_802E84CC(float a, float b, float c, float d, float e, int, int, int, int, int, int, int);
void fn_802E9798(O* o, float f);
}
extern "C" O* fn_802E82E0(float x, float y, float a, float b, float c, float d, float e, int pa3, int pa4, int pa5, int pa6, int pa7, int pa8, int pa9)
{
    O* o = fn_802E84CC(a, b, c, d, e, pa3, pa4, pa5, pa6, pa7, pa8, pa9);
    o->ffc = x;
    o->f104 = y;
    o->f100 = lbl_8038A15C[0];
    o->v16c = (void*)fn_802E9798;
    fn_802E9798(o, lbl_8038A15C[0]);
    return o;
}
