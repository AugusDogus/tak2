#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x10]; GP(void) vt; };
extern "C" {
extern char lbl_80387418[];
extern GP(O) lbl_80405930;
void fn_802CA40C(O* o, int);
}
extern "C" void fn_802CB8F4(O* o, int pa4)
{
    O* g = lbl_80405930;
    o->vt = lbl_80387418;
    if (g == o) lbl_80405930 = 0;
    fn_802CA40C(o, pa4);
}
