#include "port/types.h"
#include "math/vec.h"
struct O {
    char pad[0x1c];
    F32 f1c, f20;
    char pad2[0x2c - 0x24];
    F32 f2c, f30, f34, f38, f3c, f40;
    char pad3[0x48 - 0x44];
    F32 f48, f4c, f50, f54, f58;
};
extern "C" float fn_8018D25C(float);
extern "C" float fabsf(float);
extern "C" float fn_802FB828(O* o, float t, float x, float y) {
    float dx = x - o->f2c;
    float dy = y - o->f30;
    float dt = o->f20 - o->f1c;
    float k = (fn_8018CF54(dx * dx + dy * dy) - o->f40 * dt + o->f48) * o->f4c;
    if (k < 0.0f || k > o->f54) return 0.0f;
    float e = 1.0f - fabsf(2.0f * (k * o->f58) - 1.0f);
    float c = fn_8018D25C(k) * e * o->f50;
    if (!(dt >= o->f34)) return c * (dt / o->f34);
    dt -= o->f34;
    if (dt < o->f38) return c;
    dt -= o->f38;
    dt -= o->f3c;
    return c * (dt / -o->f3c);
}
