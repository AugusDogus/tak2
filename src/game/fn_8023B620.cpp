#include "port/types.h"
#include "game/vtab.h"
extern "C" const float lbl_803803E4[];
struct Ob {
    char d[0x30];
    VS8(f0)
    VS8(f1)
    VS1(f2)
    virtual void s17();
    VS2(f3)
    virtual void s20();
};
struct Ob2 : Ob { S32 i34, i38, i3c; F32 f40[9]; char pad[0x64 - 0x64]; F32 f64, f68, f6c, f70, f74, f78; };
extern "C" void fn_8023B620(Ob2* o, S32* a, F32* b) {
    int t = a[0];
    S32* p = &o->i34;
    int t2 = a[2];
    int t3 = a[1];
    o->i34 = t;
    p[2] = t2;
    p[1] = t3;
    for (int i = 0; i < 9; i++) o->f40[i] = b[i];
    float z = lbl_803803E4[0];
    o->f64 = z; o->f6c = z; o->f68 = z;
    o->f70 = z; o->f78 = z; o->f74 = z;
    o->s17();
    o->s20();
}
