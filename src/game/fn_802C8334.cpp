#include "port/types.h"
struct O { char pad[0x1c0]; S32 flag; char pad1[0x18]; F32 f1dc; };
extern "C" {
extern F32 lbl_8038500C[];
int fn_802D6940(void*);
float fn_802D8510(void*);
}
static inline int Bits(float x)
{
    union { float f; int i; } u;
    u.f = x;
    return u.i;
}
extern "C" float fn_802C8334(O* o)
{
    float a = lbl_8038500C[0];
    float b = a;
    if (o->flag) a = o->f1dc;
    if (fn_802D6940((char*)o + 0x4e8) > 0) b = fn_802D8510((char*)o + 0x348);
    if (Bits(a) < Bits(b)) a = b;
    return a;
}
