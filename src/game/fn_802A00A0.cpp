#include "port/types.h"
struct G { char pad[0x28]; S32 f28; };
extern "C" {
extern G lbl_803D6F84;
S16* fn_802B7F54(int);
int fn_8029FF64(int);
int fn_8029FFA4(int);
int fn_8029FF2C(int);
int fn_8029FEEC(int);
unsigned short fn_802B7F44(int, int);
int fn_802BFBEC(int id);   // takes the previous call's result, left in r3 (protoscan LEFTOVER, 2026-10-07)
void fn_802A0064(float, float, float, float, float, float, void*);
}
extern "C" void fn_802A00A0(void* o, int idx)
{
    G* g = &lbl_803D6F84;
    int off = idx * 16;
    float a = (float)*(S16*)((char*)fn_802B7F54(g->f28) + off);
    float b = (float)*(S16*)((char*)fn_802B7F54(g->f28) + off + 2);
    float c = (float)fn_8029FF64(idx);
    float d = (float)fn_8029FFA4(idx);
    float e = (float)fn_8029FF2C(idx);
    float f = (float)(short)fn_802BFBEC(fn_802B7F44(g->f28, fn_8029FEEC(idx)));
    fn_802A0064(a, b, c, d, e, f, o);
}
