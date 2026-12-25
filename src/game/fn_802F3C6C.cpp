#include "port/types.h"
extern "C" {
extern const F32 lbl_8038A3FC[];       // 0.0
void fn_802B3720(int, int);
}
struct Slot { S32 kind; F32 x, y, z; S32 v; };
struct Obj { Slot s[4]; S32 n; };
// Init: four slots (kind 3, zero vector, 0), count 0, then reset the global pair.
extern "C" void DisplayShake__Reset(Obj* o)
{
    for (int i = 0; i < 4; i++) {
        o->s[i].x = lbl_8038A3FC[0];
        o->s[i].y = lbl_8038A3FC[0];
        o->s[i].z = lbl_8038A3FC[0];
        o->s[i].v = 0;
        o->s[i].kind = 3;
    }
    o->n = 0;
    fn_802B3720(0, 0);
}
