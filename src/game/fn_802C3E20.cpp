#include "port/types.h"
struct O { char pad[8]; F32 x; char pad2[4]; F32 y; };
extern "C" int fn_802C553C(O*, float, float, float, float);
extern "C" int ZoneSphere__IntersectsRect(O* o, F32* b) {
    int r = 0;
    int in = 0;
    float x = o->x;
    float y = o->y;
    if (!(x < b[0]) && !(x > b[2]) && !(y < b[1])) in = y <= b[3];
    if (in || fn_802C553C(o, b[0], b[1], b[2], b[1]) || fn_802C553C(o, b[2], b[1], b[2], b[3]) ||
        fn_802C553C(o, b[2], b[3], b[0], b[3]) || fn_802C553C(o, b[0], b[3], b[0], b[1]))
        r = 1;
    return r;
}
