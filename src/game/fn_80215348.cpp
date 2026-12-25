#include "port/types.h"
#include "math/vec.h"
struct O { char pad[0x40]; Vec3f p; };
extern "C" void Camera__StartShake_80215320(O*, float, float, float);
extern "C" void fn_80215348(float a, float b, float c, float lo, float hi, O* o, Vec3f* p) {
    Vec3f d = *p - o->p;
    float len = d.Length();
    if (len < lo) {
        Camera__StartShake_80215320(o, a, b, c);
    } else if (len < hi) {
        float t = (hi - len) / (hi - lo);
        Camera__StartShake_80215320(o, a, b * t, c * t);
    }
}
