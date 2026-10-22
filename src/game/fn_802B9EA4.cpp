#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
extern "C" {
extern S32 lbl_803A9380[];
extern const F32 lbl_80384930[];
extern const F32 lbl_80384934[];
void fn_80323BD8(float, float, float, float, float, float);
void fn_80323C20(unsigned, unsigned, unsigned, unsigned);
}
extern "C" void fn_802B9EA4(F32* v)
{
    float w = (float)lbl_803A9380[0];
    float h = (float)lbl_803A9380[1];
    fn_80323BD8(v[0] * w, v[1] * h, v[2] * w, v[3] * h, lbl_80384930[0], lbl_80384934[0]);
    fn_80323C20((unsigned)(v[0] * w), (unsigned)(v[1] * h), (unsigned)(v[2] * w), (unsigned)(v[3] * h));
}
