#include "port/types.h"
struct E { S16 x, y, w, h; U16 v; char b[6]; };
struct G { char pad[0x28]; S32 f28; };
extern "C" {
extern G lbl_803D6F84;
E* fn_802B7F54(int);
short fn_8029FF64(int);
short fn_8029FFA4(int);
short fn_8029FF2C(int);
int fn_8029FEEC(int);
unsigned short fn_802B7F44(int, int);
int TexBind__GetHeight(int id);
void fn_802A0064(void*, float, float, float, float, float, float);
}
extern "C" void fn_802A00A0(void* o, int idx)
{
    float a = (float)fn_802B7F54(lbl_803D6F84.f28)[idx].x;
    float b = (float)fn_802B7F54(lbl_803D6F84.f28)[idx].y;
    float c = (float)fn_8029FF64(idx);
    float d = (float)fn_8029FFA4(idx);
    float e = (float)fn_8029FF2C(idx);
    int r = fn_8029FEEC(idx);
    float f = (float)(short)TexBind__GetHeight(fn_802B7F44(lbl_803D6F84.f28, r));
    fn_802A0064(o, a, b, c, d, e, f);
}
