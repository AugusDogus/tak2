#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
struct R { S32 pad[4]; F32 f10; F32 f14; };
struct O { char pad[0x2c]; F32 f2c, f30; char pad1[0x1a4]; F32 f1d8, f1dc, f1e0, f1e4; char pad2[0x354]; S32 mode; };
static inline int Bits(float x)
{
    union { float f; int i; } u;
    u.f = x;
    return u.i;
}
extern "C" {
extern F32 lbl_80385010[];
void fn_802D8550(void*, void*);   // out a2=6
void fn_802D3004(void*, float, float);
void fn_802D5154(void*);
}
extern "C" void fn_802C83CC(O* o)
{
    R r;
    fn_802D8550((char*)o + 0x348, &r);
    float f8 = r.f14;
    float f12 = o->f1dc;
    float f7 = f12 * o->f1e4;
    float f13 = o->f1e0;
    float f11 = o->f1d8 * f13;
    float f6 = r.f10;
    f13 = f11 + f6;
    float f0 = f7;
    if (Bits(f7) < Bits(f8)) f0 = f8;
    if (*(S32*)&o->f2c == 0) o->f2c = f13;
    if (*(S32*)&o->f30 == 0) o->f30 = f0;
    float k = lbl_80385010[0];
    float f30 = 0, f31 = 0;
    f13 = f13 * k;
    float f9 = o->f30 * k;
    float f1 = o->f2c * k - f13;
    switch (o->mode) {
    case 0:
        f31 = f1 + f11;
        f30 = f9 - f8 * k;
        break;
    case 1:
        f31 = f1 - f6;
        f30 = f9 - f8 * k;
        break;
    case 2:
        f30 = f7 * k + f9 - f8;
        f31 = f1 + f11;
        break;
    case 3:
        f30 = f7 * k + f9 - f8;
        f31 = f1 - f6;
        break;
    }
    fn_802D3004((char*)o + 0x1ac, f1, f9 - f7 * lbl_80385010[0]);
    fn_802D3004((char*)o + 0x348, f31, f30);
    fn_802D5154(o);
}
