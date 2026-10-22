#include "port/types.h"
#include "game/vtab.h"
struct O { char a[8]; U32 fl; char b[0x24]; F32 f30; char c[4]; S32 v38; };
extern "C" {
extern F32 lbl_80384050[];
void fn_802A1BE4(O* o, int);
}
extern "C" void fn_802A1B94(O* o, int pa4)
{
    o->v38 = 3;
    fn_802A1BE4(o, pa4);
    unsigned fl = o->fl;
    float k = lbl_80384050[0];
    fl &= ~7;
    fl |= 1;
    o->f30 = k;
    o->fl = fl;
}
