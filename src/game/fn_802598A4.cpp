#include "port/types.h"
#include "game/vtab.h"
extern "C" const float lbl_80381718[];
struct Ob {
    char d[0x30];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS8(f4)
    VS1(f5)
    virtual F32* s41();
};
struct V { F32 x, y, z; };
struct Ob2 : Ob { char pad[0x138 - 0x34]; char pad2[0x1c]; F32 f154; char pad3[0x1c]; V v174; S8 pad4; };
extern "C" void fn_802598A4(Ob2* o, float f) {
    char* b = (char*)o + 0x138;
    F32* p = *(GP(F32)*)(b + 0x24);
    float r = *(F32*)(b + 0x1c);
    float x0 = p[0] - r, z0 = p[2] - r, x1 = p[0] + r, z1 = p[2] + r;
    F32* d = o->s41();
    if (d[0] >= lbl_80381718[0]) x1 = d[0] * f + x1; else x0 = d[0] * f + x0;
    if (d[2] >= lbl_80381718[0]) z1 = d[2] * f + z1; else z0 = d[2] * f + z0;
    F32* q = (F32*)((char*)o + 0x174);
    q[0] = x0;
    q[3] = z1;
    q[1] = z0;
    q[2] = x1;
}
