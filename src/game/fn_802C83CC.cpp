#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
struct R { S32 pad[4]; F32 f10; F32 f14; };
struct O { char pad[0x2c]; F32 f2c, f30; char pad1[0x1a4]; F32 f1d8, f1dc, f1e0, f1e4; char pad2[0x354]; S32 mode; };
static inline int Bits(float x) { union { float f; int i; } u; u.f = x; return u.i; }
static inline float Max(float a, float b) { if (Bits(a) < Bits(b)) return b; return a; }
extern "C" {
void fn_802D8550(void*, void*);   // out a2=6
void fn_802D3004(void*, float, float);
void fn_802D5154(void*);
}
extern "C" void fn_802C83CC(O* o)
{
    R r;
    fn_802D8550((char*)o + 0x348, &r);
    float w = r.f10, h = r.f14;
    float w1 = o->f1d8 * o->f1e0;
    float h1 = o->f1dc * o->f1e4;
    float tw = w1 + w;
    float th = Max(h1, h);
    if (*(S32*)&o->f2c == 0) o->f2c = tw;
    if (*(S32*)&o->f30 == 0) o->f30 = th;
    float x, y;
    float cx = o->f2c * 0.5f - tw * 0.5f;
    float cy = o->f30 * 0.5f;
    switch (o->mode) {
    case 0: x = cx + w1; y = cy - h * 0.5f; break;
    case 1: x = cx - w; y = cy - h * 0.5f; break;
    case 2: x = cx + w1; y = cy + h1 * 0.5f - h; break;
    case 3: x = cx - w; y = cy + h1 * 0.5f - h; break;
    }
    fn_802D3004((char*)o + 0x1ac, cx, cy - h1 * 0.5f);
    fn_802D3004((char*)o + 0x348, x, y);
    fn_802D5154(o);
}
