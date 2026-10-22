#include "port/types.h"
#include "game/vtab.h"
struct Ob {
    char d[0x198];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS3(f4)
    virtual void s35(float a, float b, float c, float d);
};
extern "C" const float lbl_80385390[];
extern "C" void fn_802D34A8(Ob* o, int a, int b, int c, int d) {
    float k = lbl_80385390[0];
    o->s35((float)a * k, (float)b * k, (float)c * k, (float)d * k);
}
