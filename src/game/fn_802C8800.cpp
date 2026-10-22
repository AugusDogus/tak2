#include "port/types.h"
struct O { char pad[0x2c]; F32 f2c, f30; char pad1[0x7d8]; S32 i80c, i810, i814, i818; };
extern "C" {
extern F32 lbl_80385020[];
extern F32 lbl_80385024[];
extern F32 lbl_80385028[];
extern F32 lbl_8038502C[];
void fn_802D3130(void*, float, float);
void fn_802D3004(void*, float, float);
}
extern "C" void fn_802C8800(O* o)
{
    int a = o->i810;
    int b = o->i80c;
    int c = o->i818;
    float f30 = o->f2c;
    float g = o->f30 - (f30 + f30);
    float n = (float)(b - a + c);
    float f29 = f30 * lbl_80385020[0];
    float fc = (float)c;
    f29 = (g - f29) / n;
    float f31 = f29 * fc;
    char* c1 = (char*)o + 0x19c;
    char* c2 = (char*)o + 0x338;
    char* c3 = (char*)o + 0x4d4;
    char* c4 = (char*)o + 0x670;
    fn_802D3130(c1, f30, g);
    fn_802D3004(c1, lbl_80385024[0], f30);
    fn_802D3130(c2, o->f2c, f30);
    fn_802D3004(c2, lbl_80385024[0], lbl_80385024[0]);
    fn_802D3130(c3, o->f2c, f30);
    fn_802D3004(c3, lbl_80385024[0], o->f30 - f30);
    fn_802D3130(c4, o->f2c * lbl_80385028[0], f31);
    float f1 = o->f2c * lbl_8038502C[0];
    fn_802D3004(c4, f1, f29 * (float)o->i814 + f1);
}
