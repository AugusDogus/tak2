// ppcdiff-run: --sane PPC_RET=fn_8028A884=0
// ppcdiff-run: --sane PPC_RET=fn_8028A884=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000008=0x40000000,a1+0x43c=0x3f000000
// ppcdiff-run: --sane PPC_RET=fn_8028A884=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000008=0,a1+0x43c=0x3f000000
// ppcdiff-run: --sane PPC_RET=fn_8028A884=0x92000000 PPC_POKE=0x92000000=0xbf800000,0x92000008=0,a1+0x43c=0x3f000000
// ppcdiff-run: --sane PPC_RET=fn_8028A884=0x92000000 PPC_POKE=0x92000000=0,0x92000008=0,a1+0x43c=0x3f000000
// ppcdiff-run: --sane PPC_RET=fn_8028A884=0x92000000 PPC_POKE=0x92000000=0,0x92000008=0,a1+0x43c=0x3dcccccd
// ppcdiff-run: --sane PPC_RET=fn_8028A884=0x92000000 PPC_POKE=0x92000000=0,0x92000008=0,a1+0x43c=0xbdcccccd
// ppcdiff-run: --sane PPC_RET=fn_8028A884=0x92000000 PPC_POKE=0x92000000=0,0x92000008=0,a1+0x43c=0x459c4000
// ppcdiff-run: --sane PPC_RET=fn_8028A884=0x92000000 PPC_POKE=0x92000000=0,0x92000008=0,a1+0x43c=0xc59c4000
// ppcdiff-run: --sane PPC_RET=fn_8028A884=0x92000000 PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
struct Prop {
    char p0[0x43c];
    F32 heading;                         // 0x43c
    char p440[0x764 - 0x440];
    F32 sway;                            // 0x764
    U32 flags;                           // 0x768
};
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
float fn_8018C24C(float, float);         // atan2f
float fn_8018D424(float);                // sin
Vec3f* fn_8028A884(void);                // wind vector, if any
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
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
// Wind sway seed of a dangling prop: the sway is cleared (and flag 0x40000000) and, with wind, set to the sine of
// the wind heading relative to the prop's heading, pushed to at least 0.1 in magnitude.
extern "C" void fn_800A29D0(Prop* s)
{
    s->sway = 0.0f;
    s->flags &= ~0x40000000u;
    Vec3f* w = fn_8028A884();
    if (!w) return;
    s->sway = fn_8018D424(WrapPi(Yaw(*w) - s->heading));
    if (s->sway < 0.0f)
        s->sway = Min(s->sway, -0.1f);
    else
        s->sway = Max(s->sway, 0.1f);
}
