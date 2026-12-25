#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;
float fn_8018C24C(float, float);
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_802A3DD8(void*, float, Vec3f*);
}
struct Arc { S32 ok, i4, i8; Vec3f from; Vec3f vel; F32 accel, f28, time; Vec3f to; };
extern "C" Vec3f* fn_801B6B30(Arc*, float);
struct O { char pad[0x28]; GP(Arc) arc; F32 radius; F32 step; GP(char) recs; S32 cap; S32 cur; };
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (y > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float Yaw(const Vec3f& d) { return Atan2(d.x, d.z); }
extern "C" void fn_802A470C(O* o, float dt)
{
    o->cur = 0;
    Vec3f dir = o->arc->vel;
    float a = Yaw(dir);
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    Vec3f side(c * o->radius, 0.0f, s * -o->radius);
    Vec3f seg[2];
    float t = 0.0f;
    while (o->cur < o->cap - 1) {
        Vec3f p = *fn_801B6B30(o->arc, t);
        seg[0] = p - side;
        seg[1] = p + side;
        fn_802A3DD8(o, dt, seg);
        t += o->step;
    }

}
