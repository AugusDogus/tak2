#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0xc0]; GP(O) c0; };
extern "C" {
O* Skeleton__GetBoneById(void* o, unsigned i);
F32* fn_802AE24C(O* o);
}
extern "C" int Skeleton__GetBoneWorldRotation(void* o, unsigned i, F32* out)
{
    O* e = Skeleton__GetBoneById(o, i);
    if (e) {
        O* t = e->c0;
        if (!t) t = e;
        F32* s = fn_802AE24C(t);
    out[0] = s[0];
    out[1] = s[1];
    out[2] = s[2];
    out[3] = s[3];
    out[4] = s[4];
    out[5] = s[5];
    out[6] = s[6];
    out[7] = s[7];
    out[8] = s[8];
    out[9] = s[9];
    out[10] = s[10];
    out[11] = s[11];
    out[12] = s[12];
    out[13] = s[13];
    out[14] = s[14];
    out[15] = s[15];
    }
}
