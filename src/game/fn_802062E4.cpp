#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) { x = a; y = b; z = c; }
    V3 operator-(const V3& o) const { return V3(x - o.x, y - o.y, z - o.z); }
};
struct O { char pad[0x34]; V3 pos; };
extern "C" {
extern F32 lbl_80406F68;   // pi
float atan2f(float, float);
float sqrtf(float);
void fn_802057D4(O*, float, float, float);
void fn_80205B5C(O*, float, float, float);
}
inline float Atan2(float y, float x)
{
    float r;
    if (x == 0.0f) {
        if (y == 0.0f) r = 0.0f;
        else if (y > 0.0f) r = lbl_80406F68 * 0.5f;
        else r = -lbl_80406F68 * 0.5f;
    } else r = atan2f(y, x);
    return r;
}
inline float LenXZ(const V3& v) { return sqrtf(v.x * v.x + v.z * v.z); }
inline float Pitch(const V3& v) { return Atan2(-v.y, LenXZ(v)); }
inline float Yaw(const V3& v) { return Atan2(v.x, v.z); }
extern "C" void fn_802062E4(O* o, V3* t, float a, float b)
{
    V3 d = *t - o->pos;
    fn_802057D4(o, Pitch(d), a, b);
    fn_80205B5C(o, Yaw(d), a, b);
}
