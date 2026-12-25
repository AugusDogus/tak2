#include "port/types.h"
extern "C" const float lbl_8038A804[];
struct O { char pad[0x1c]; F32 t; };
extern "C" int WaterWaveGenerator__Step(O* o, float d) {
    if (o->t != lbl_8038A804[0]) {
        float t = o->t - d;
        o->t = t;
        if (t <= lbl_8038A804[0]) return 1;
    }
    return 0;
}
