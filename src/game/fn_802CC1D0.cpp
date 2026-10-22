#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
struct O {
    char pad[0x46c];
    GP(unsigned char) p0; S32 i0;
    GP(signed char) p1; S32 i1;
    GP(U16) p2; S32 i2;
    GP(S16) p3; S32 i3;
    GP(S32) p4; S32 i4;
    GP(S32) p5; S32 i5;
    GP(F32) p6; S32 i6;
};
extern "C" {
extern char lbl_80385100[];
extern char lbl_80385104[];
int fn_802D6284(char*, ...);
void fn_802C9CEC(O*, int);
}
extern "C" void fn_802CC1D0(O* o, int id) {
    if (o->i0 == id && o->p0) { fn_802D6284(lbl_80385100, *o->p0); return; }
    if (o->i1 == id && o->p1) { fn_802D6284(lbl_80385100, *o->p1); return; }
    if (o->i2 == id && o->p2) { fn_802D6284(lbl_80385100, *o->p2); return; }
    if (o->i3 == id && o->p3) { fn_802D6284(lbl_80385100, *o->p3); return; }
    if (o->i4 == id && o->p4) { fn_802D6284(lbl_80385100, *o->p4); return; }
    if (o->i5 == id && o->p5) { fn_802D6284(lbl_80385100, *o->p5); return; }
    if (o->i6 == id && o->p6) { fn_802D6284(lbl_80385104, (double)*o->p6); return; }
    fn_802C9CEC(o, id);
}
