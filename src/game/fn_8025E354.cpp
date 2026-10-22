#include "port/types.h"
struct O { GP(void) a; S32 b; S32 c; GP(char) vt; };
extern "C" { extern char lbl_80382A40[]; }
extern "C" O* fn_8025E354(O* o, void* a)
{
    o->vt = lbl_80382A40;
    o->a = a;
    o->b = 0;
    o->c = 0;
    return o;
}
