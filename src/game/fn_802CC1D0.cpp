#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
struct O {
    char pad[0x46c];
    GP(U8) p0; S32 i0;
    GP(signed char) p1; S32 i1;
    GP(U16) p2; S32 i2;
    GP(S16) p3; S32 i3;
    GP(S32) p4; S32 i4;
    GP(S32) p5; S32 i5;
    GP(F32) p6; S32 i6;
};
extern "C" {
const char* fn_802D6284(const char* fmt, ...);   // sprintf into a static buffer
const char* fn_802C9CEC(O*, int);
}
// Text of the menu entry's variable.
extern "C" const char* fn_802CC1D0(O* o, int id)
{
    if (o->i0 == id && o->p0) return fn_802D6284("%d", *o->p0);
    if (o->i1 == id && o->p1) return fn_802D6284("%d", *o->p1);
    if (o->i2 == id && o->p2) return fn_802D6284("%d", *o->p2);
    if (o->i3 == id && o->p3) return fn_802D6284("%d", *o->p3);
    if (o->i4 == id && o->p4) return fn_802D6284("%d", *o->p4);
    if (o->i5 == id && o->p5) return fn_802D6284("%d", *o->p5);
    if (o->i6 == id && o->p6) return fn_802D6284("%0.4f", *o->p6);
    return fn_802C9CEC(o, id);
}
