// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" void fn_802F449C(void*);
struct Vec3 { F32 x, y, z; void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct Leaf { GP(F32) mtx; S32 m04; Vec3 vel; Vec3 spin; Vec3 pos; F32 rot[9]; char pad[0xB0 - 0x50]; S32 mB0; };
extern "C" void LeafSystem__InitLeafInstance(Leaf* o, int src) {
    Vec3* pos = &o->pos;
    fn_802F449C(pos);
    o->mB0 = src;
    o->vel.Zero(); o->spin.Zero();
    F32* m = o->mtx;
    if (m) {
        F32* d = o->rot;
        d[0] = m[0]; d[1] = m[1]; d[2] = m[2];
        d[3] = m[4]; d[4] = m[5]; d[5] = m[6];
        d[6] = m[8]; d[7] = m[9]; d[8] = m[10];
        float x = m[12], y = m[13], z = m[14];
        o->pos.x = x; pos->y = y; pos->z = z;
    }
}
