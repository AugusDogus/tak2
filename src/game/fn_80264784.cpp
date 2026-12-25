#include "port/types.h"
struct O { char name[0x1f]; char b1f; S32 i20; S32 i24; S32 i28; F32 f2c; F32 f30; char pad[8]; GP(char) vt; };
extern "C" {
extern char lbl_803825E0[];
extern F32 lbl_80381D00[];
extern F32 lbl_80381D04[];
int strncpy(void*, const char*, int);
}
extern "C" O* SfxPlayer__ConstructBase(O* o, const char* name, int a, int b)
{
    o->i20 = a;
    o->vt = lbl_803825E0;
    o->i24 = b;
    strncpy(o, name, 0x1f);
    float x = lbl_80381D00[0];
    float y = lbl_80381D04[0];
    o->b1f = 0;
    o->i28 = 0;
    o->f2c = x;
    o->f30 = y;
    return o;
}
