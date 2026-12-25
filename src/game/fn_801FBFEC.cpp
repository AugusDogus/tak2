#include "port/types.h"
#include "math/vec.h"
extern "C" float fn_8018D424(float);   // sinf
extern "C" float fn_8018D25C(float);   // cosf
struct M33 : Mtx33 {
    void SetRotY(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c;    m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s;    m[7] = 0.0f; m[8] = c;
    }
};
static inline void AddY(Vec3f& v, float y) { v.y += y; }
struct Actor {
    char p0[0x34];
    Vec3f pos;
};
struct Target {
    GP(Actor) owner;
    S32 state;
    S32 f8, fc;
    Vec3f dest;                        // 0x10
    char p1c[0x90 - 0x1c];
    S32 f90, f94, f98;
};
// Places the goal at the given distance along a heading from the owner's position, raised by half a unit; sets the two flags.
extern "C" void fn_801FBFEC(Target* t, float yaw, float dist)
{
    M33 m;
    M33& r = m;
    r.SetRotY(yaw);
    Vec3f v(0.0f, 0.0f, dist);
    v = v * m;
    t->dest = t->owner->pos;
    AddY(t->dest, 0.5f);
    t->dest += v;
    t->f90 = 1;
    t->f98 = 1;
}
