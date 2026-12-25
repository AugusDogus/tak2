#include "port/types.h"
struct Col { U32 v; };
struct Clip { S32 a; F32 f1; Col x; Col y; S32 c; F32 f2; F32 f3; };
struct Fades { char pad[0x13c]; Clip presets[3]; };
extern "C" {
extern Fades lbl_803A8D54;
void fn_80299760(int a, Col p, Col q, float f1, int c, int d, int e, float f2, float f3);
}
extern "C" void fn_80299590(int i, int d, int e)
{
    fn_80299760(lbl_803A8D54.presets[i].a, lbl_803A8D54.presets[i].x, lbl_803A8D54.presets[i].y, lbl_803A8D54.presets[i].f1, lbl_803A8D54.presets[i].c, d, e, lbl_803A8D54.presets[i].f2, lbl_803A8D54.presets[i].f3);
}
