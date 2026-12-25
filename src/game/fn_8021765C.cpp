#include "port/types.h"
#include "math/vec.h"
struct LinkCamera { char p0[0x24]; F32 yaw, pitch, minPitch, maxPitch; };
struct Player { char p0[0x40]; Vec3f pos; };
extern "C" {
extern F32 lbl_80406F68;        // pi
extern GP(Player) lbl_8040572C;
int fn_80217BAC(LinkCamera*, Vec3f*);  // out a2=3
float fn_8018C24C(float, float);
}
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (y > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float LenXZ(const Vec3f& v) { return fn_8018CF54(v.x * v.x + v.z * v.z); }
static inline float Yaw(const Vec3f& d) { return Atan2(d.x, d.z); }
static inline float Pitch(const Vec3f& d) { float y = d.y; return Atan2(y, LenXZ(d)); }
extern "C" void fn_8021765C(LinkCamera* o)
{
    Vec3f v;
    fn_80217BAC(o, &v);
    Vec3f d = lbl_8040572C->pos - v;
    o->yaw = Yaw(d);
    o->pitch = Pitch(d);
    if (!(o->pitch >= o->minPitch)) o->pitch = o->minPitch;
    if (!(o->pitch <= o->maxPitch)) o->pitch = o->maxPitch;
}
