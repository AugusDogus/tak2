#include "port/types.h"
#include "game/vtab.h"
struct Ob {
    char d[0x198];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS7(f3)
    virtual void s31(float a, float b, float c, float d);
};
extern "C" const float lbl_80385368[];
extern "C" void fn_802D3300(Ob* o, int a, int b, int c, int d) {
    float k = lbl_80385368[0];
    o->s31((float)a * k, (float)b * k, (float)c * k, (float)d * k);
}
