#include "port/types.h"
struct O { S32 a; S32 b; S32 c; GP(char) vt; S32 f10; };
struct P { char pad[0x70]; S32 f70; };
extern "C" {
extern char lbl_80382048[];
void fn_8025E354(void*, void*);
}
extern "C" O* fn_80263E80(O* o, P* p)
{
    fn_8025E354(o, p);
    o->vt = lbl_80382048;
    o->f10 = p->f70;
    return o;
}
