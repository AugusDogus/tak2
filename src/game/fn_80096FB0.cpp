#include "port/types.h"
// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000008=0x40000000,0x92000034=0,0x9200003c=0
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000008=0,0x92000034=0,0x9200003c=0
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0xbf800000,0x92000008=0,0x92000034=0,0x9200003c=0
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0,0x92000008=0,0x92000034=0,0x9200003c=0
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000008=0,0x92000034=0,0x9200003c=0,0x80406F68=0x457a0000
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000008=0xbf800000,0x92000034=0,0x9200003c=0,0x80406F68=0x3f000000
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0xbf800000,0x92000008=0xbf800000,0x92000034=0,0x9200003c=0,0x80406F68=0x3f000000
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
char* fn_802AB650(void*, void*);         // pop an object argument
float fn_802AB6B8(void*, void*);         // pop a float argument
float fn_8018C24C(float, float);         // atan2f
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
    return fn_8018C24C(x, z);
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
extern "C" void fn_80096FB0(void* vm, void* ctx)
{
    Player* pl = (Player*)fn_802AB650(vm, ctx);
    float t = fn_802AB6B8(vm, ctx);
    Vec3f* to = (Vec3f*)fn_802AB650(vm, ctx);
    Vec3f p = pl->pos;
    pl->yaw = WrapPi(Heading(p, *to));
    fn_8010F474((char*)pl, *to, t);
}
