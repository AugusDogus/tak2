#include "port/types.h"
struct O { S32 a, b, c, d; GP(char) vt; };
extern "C" { extern char lbl_80387AB0[]; }
extern "C" O* fn_802CC34C(O* o)
{
    o->vt = lbl_80387AB0;
    o->a = 0;
    o->b = 0;
    o->c = 0;
    o->d = 0;
    return o;
}
