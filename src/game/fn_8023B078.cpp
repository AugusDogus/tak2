#include "port/types.h"
#include "game/vtab.h"
extern "C" {
float fn_8018D424(float);
float fn_8018D25C(float);
}
struct V3 {
    F32 x, y, z;
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
struct M3 {
    F32 m[9];
    void SetRotationY(float ang) {
        float s = fn_8018D424(ang);
        float c = fn_8018D25C(ang);
        m[0] = c;    m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s;    m[7] = 0.0f; m[8] = c;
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
    V3 v64;
    V3 v70;
};
extern "C" void fn_8023B078(O* o, float x, float y, float ang) {
    o->v34.Set(x, 0.0f, y);
    o->m40.SetRotationY(ang);
    o->v64.Zero();
    o->v70.Zero();
    o->P();
    o->Q();
}
