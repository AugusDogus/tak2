#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
char* ts_PopInt(void*, void*);         // pop an object argument
float ts_PopFloat(void*, void*);         // pop a float argument
float atan2f(float, float);         // atan2f
void fn_8010F474(char*, const Vec3f&, float);  // in a2=3   move the player to a point over a time
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
static inline float Heading(const Vec3f& from, const Vec3f& to) { return Atan2(to.x - from.x, to.z - from.z); }
struct Player {
    char p0[0x34];
    Vec3f pos;
    char p40[0x36c - 0x40];
    F32 yaw;
};
// Script command "walk to": pops the player, a time and a target object; turns the player to face the
// target and moves it to the target's position over the time.
extern "C" void Launch__AvatarTarget(void* vm, void* ctx)
{
    Player* pl = (Player*)ts_PopInt(vm, ctx);
    float t = ts_PopFloat(vm, ctx);
    Vec3f* to = (Vec3f*)ts_PopInt(vm, ctx);
    Vec3f p = pl->pos;
    pl->yaw = WrapPi(Heading(p, *to));
    fn_8010F474((char*)pl, *to, t);
}
