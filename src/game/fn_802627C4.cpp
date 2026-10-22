#include "port/types.h"
extern "C" { extern F32 lbl_8040579C; extern const F32 lbl_80381C00[]; extern const F32 lbl_80381C04[]; float fn_8018C860(float a, float b); void fn_80262888(void* o, int v); }
struct P { char pad[8]; S32 c8; };
struct O { char pad[8]; F32 f8; char pad2[8]; GP(P) p14; };
extern "C" void fn_802627C4(O* o, float f) {
    o->f8 = f;
    float a = (f + lbl_8040579C) * lbl_80381C00[0];
    int c = o->p14->c8;
    float r = fn_8018C860(lbl_80381C04[0], a);
    int v = (int)((float)c * r);
    if (v < 0) v = 0;
    else if (v > 100000) v = 100000;
    fn_80262888(o, v);
}
