#include "port/types.h"
#include "math/vec.h"
struct O {
    char pad[0x1c];
    F32 f1c;
    char pad1[0x20 - 0x20];
    F32 f20;
    char pad2[0x2c - 0x24];
    F32 f2c, f30, f34, f38, f3c, f40;
    char pad3[0x48 - 0x44];
    F32 f48, f4c, f50, f54, f58;
};
extern "C" float lbl_8038A814[];
extern "C" float lbl_8038A818[];
extern "C" float fn_8018D25C(float);
extern "C" float fabsf(float);
extern "C" float fn_802FB828(O* o, float t, float x, float y) {
    float dt = o->f20 - o->f1c;
    float dx = x - o->f2c;
    float dy = y - o->f30;
    float len = fn_8018CF54(dx * dx + dy * dy);
    float k = (len - o->f40 * dt + o->f48) * o->f4c;
    float zero = lbl_8038A814[0];
    if (k < zero || k > o->f54) return zero;
    float one = lbl_8038A818[0];
    float e = one - fabsf(k * o->f58 + k * o->f58 - one);
    float c = fn_8018D25C(k) * e * o->f50;
    if (!(dt > o->f34)) return c * (dt / o->f34);
    float d2 = dt - o->f34;
    if (d2 < o->f38) return c;
    d2 = d2 - o->f38;
    d2 = d2 - o->f3c;
    return c * (d2 / -o->f3c);
}
