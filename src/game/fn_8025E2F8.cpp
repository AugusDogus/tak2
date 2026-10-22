#include "port/types.h"
struct P { char pad[8]; S32 f8; };
struct O { S32 a; S32 f4; };
extern "C" {
extern S32 lbl_804070B0;
extern S32 lbl_804070AC;
extern S32 lbl_804070B4;
void fn_8026B4A4(void*, int, int);
}
extern "C" void fn_8025E2F8(O* o, P* p)
{
    o->f4 = p->f8;
    fn_8026B4A4(o, lbl_804070B0, 0);
    fn_8026B4A4(o, lbl_804070AC, 1);
    fn_8026B4A4(o, lbl_804070B4, 1);
}
