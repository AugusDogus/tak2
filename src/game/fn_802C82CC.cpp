#include "port/types.h"
struct O { char pad[0x1c0]; S32 flag; char pad1[0x14]; F32 f1d8; };
extern "C" {
extern F32 lbl_80385008[];
int fn_802D6940(void*);
float fn_802D84D0(void*);
}
extern "C" float fn_802C82CC(O* o)
{
    float f = lbl_80385008[0];
    if (o->flag) f = o->f1d8;
    if (fn_802D6940((char*)o + 0x4e8) > 0) f += fn_802D84D0((char*)o + 0x348);
    return f;
}
