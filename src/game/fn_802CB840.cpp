#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x10]; GP(void) vt; char b[0xac]; S32 vc0; char c[0x394]; F32 f458; F32 f45c; F32 f460; S32 v464; S32 v468; S32 v46c; S32 v470; S32 v474; S32 v478; S32 v47c; S32 v480; S32 v484; S32 v488; S32 v48c; S32 v490; S32 v494; S32 v498; S32 v49c; S32 v4a0; };
extern "C" {
extern char lbl_80387418[];
extern GP(O) lbl_80405930;
extern F32 lbl_803850E0[], lbl_803850E4[];
O* fn_802CA374(O* o);
}
extern "C" O* fn_802CB840(O* o)
{
    fn_802CA374(o);
    O* g = lbl_80405930;
    o->vt = lbl_80387418;
    if (g == 0) lbl_80405930 = o;
    float a = lbl_803850E0[0];
    int z = 0;
    float b = lbl_803850E4[0];
    int m = -1;
    o->f460 = a;
    o->f45c = b;
    o->v49c = z;
    o->v4a0 = m;
    o->vc0 = z;
    o->f458 = a;
    o->v464 = z;
    o->v46c = z;
    o->v474 = z;
    o->v47c = z;
    o->v484 = z;
    o->v48c = z;
    o->v494 = z;
    o->v468 = m;
    o->v470 = m;
    o->v478 = m;
    o->v480 = m;
    o->v488 = m;
    o->v490 = m;
    o->v498 = m;
    return o;
}
