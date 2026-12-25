#include "port/types.h"
struct O { char pad[0x3d4]; S32 w; S32 h; char p2[0x10]; GP(F32) arr; };
extern "C" void WaterCell__SetPhysicsHeight(O* o, int x, int y, float f) {
    if (x <= 0) return;
    if (x >= o->h) return;
    if (y <= 0) return;
    if (y >= o->h) return;
    o->arr[x + y * o->w] = f;
}
