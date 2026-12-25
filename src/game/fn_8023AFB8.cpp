#include "port/types.h"
#include "game/vtab.h"
struct V3 {
    F32 x, y, z;
    void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
struct M3 {
    F32 m[9];
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
};
struct Ob {
    char d[0x30];
    VS8(f0)
    VS8(f1)
    VS1(f2)
    virtual void s17();
    VS2(f3)
    virtual void s20();
};
struct Ob2 : Ob {
    V3 v34;
    M3 m40;
    V3 v64;
    V3 v70;
};
extern "C" void fn_8023AFB8(Ob2* o) {
    o->v34.Zero();
    o->m40.SetIdentity();
    o->v64.Zero();
    o->v70.Zero();
    o->s17();
    o->s20();
}
