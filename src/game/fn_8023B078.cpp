#include "port/types.h"
#include "game/vtab.h"
struct V3 {
    F32 x, y, z;
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    void Set(float a) { x = a; y = a; z = a; }
};
struct M3 {
    F32 m[9];
    void Set(float c, float s, float k0, float k1) {
        m[0] = c; m[1] = k0; m[2] = -s;
        m[3] = k0; m[4] = k1; m[5] = k0;
        m[6] = s; m[7] = k0; m[8] = c;
    }
};
struct OB {
    char pad[0x30];
    VS8(a) VS8(b) VS1(z)
    virtual void P();
    VS2(c)
    virtual void Q();
};
struct O : OB {
    V3 v34;
    M3 m40;
    char pad2[0x64 - 0x64];
    V3 v64;
    V3 v70;
};
extern "C" {
extern const F32 lbl_803803D4[];
extern F32 lbl_803803D8[];
float fn_8018D424(float);
float fn_8018D25C(float);
}
extern "C" void fn_8023B078(O* o, float x, float y, float ang) {
    float k0 = lbl_803803D4[0];
    o->v34.Set(x, k0, y);
    M3* mp = &o->m40;
    float s = fn_8018D424(ang);
    float c = fn_8018D25C(ang);
    mp->Set(c, s, k0, lbl_803803D8[0]);
    o->v64.Set(k0);
    o->v70.Set(k0);
    o->P();
    o->Q();
}
