#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
struct V { F32 x, y, z; };
struct O { char pad[0x1c]; S32 i1c; S32 i20; char pad1[8]; F32 f2c, f30; char pad2[0x3c]; F32 p70[1]; };
static inline int Bits(float x)
{
    union { float f; int i; } u;
    u.f = x;
    return u.i;
}
extern "C" void fn_802D44E0(O* o, F32* m, V* out)
{
    float a = o->f2c;
    float b = o->f30;
    if (Bits(a) == 0) a = (float)o->i1c;
    if (Bits(b) == 0) b = (float)o->i20;
    F32* base = (F32*)((char*)o + 0x70);
    F32* s = (F32*)((char*)o + 0xf0);
    for (int i = 0; i < 4; i++) {
        float t = s[i * 2 + 1] * b + base[i * 8 + 1];
        float u = s[i * 2] * a + base[i * 8];
        V tmp;
        tmp.x = u * m[0] + t * m[4] + m[12];
        tmp.y = u * m[1] + t * m[5] + m[13];
        tmp.z = u * m[2] + t * m[6] + m[14];
        out[i] = tmp;
    }
}
