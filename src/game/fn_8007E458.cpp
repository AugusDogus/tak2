#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Seek { Vec3f pos; F32 yaw; F32 pitch; S32 pad14; F32 best; F32 hyst; F32 yawCone; F32 pitchCone; GP(char) cur; S32 sticky; };
extern "C" {
extern F32 lbl_80406F68;
extern F32 lbl_80406F6C;
float fn_8018C24C(float, float);
int fn_800D7A8C(char*, char*);
}
static inline float Atan2(float y, float x)
{
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
// Reject garbage angle deltas.
static inline float Sane(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    return a;
}
static inline float WrapPi(float a)
{
    float pi = lbl_80406F68;
    while (a < -pi) a += lbl_80406F6C;
    while (a > pi) a -= lbl_80406F6C;
    return a;
}
// Target selection: keep `a` when it is closer than the current best (with hysteresis against the
// current target) and inside the yaw and pitch cones (owns its literals).
extern "C" void fn_8007E458(Seek* s, char* a)
{
    Vec3f d;
    d = F(Vec3f, a, 0x34) - s->pos;
    float dist2 = (d * d).Ref().Sum();
    float best = s->best;
    if (s->sticky && s->cur) {
        if (fn_800D7A8C(a, s->cur)) best = s->hyst;
        else if (fn_800D7A8C(s->cur, a)) return;
        else best = s->best;
    }
    if (!(dist2 < best)) return;
    float dy = WrapPi(Sane(s->yaw - Atan2(d.x, d.z)));
    if (!(__builtin_fabs(dy) < s->yawCone)) return;
    float up = -d.y;
    float dp = WrapPi(Sane(s->pitch - Atan2(up, fn_8018CF54(d.x * d.x + d.z * d.z))));
    if (!(__builtin_fabs(dp) < s->pitchCone)) return;
    s->best = dist2;
    s->cur = a;
}
// ppcdiff-run: PPC_POKE=a1+0=0,a1+4=0,a1+8=0,a1+0xc=0,a1+0x10=0,a1+0x18=0x42c80000,a1+0x1c=0x43480000,a1+0x20=0x3f000000,a1+0x24=0x3f000000,a1+0x2c=0,a1+0x28=0,a2+0x34=0,a2+0x38=0,a2+0x3c=0x40a00000
// ppcdiff-run: PPC_POKE=a1+0=0,a1+4=0,a1+8=0,a1+0xc=0,a1+0x10=0,a1+0x18=0x42c80000,a1+0x1c=0x43480000,a1+0x20=0x3f000000,a1+0x24=0x3f000000,a1+0x2c=1,a1+0x28=0x92700000,a2+0x34=0,a2+0x38=0,a2+0x3c=0x40a00000 PPC_RET=fn_800D7A8C=1
// ppcdiff-run: PPC_POKE=a1+0=0,a1+4=0,a1+8=0,a1+0xc=0,a1+0x10=0,a1+0x18=0x42c80000,a1+0x1c=0x43480000,a1+0x20=0x3f000000,a1+0x24=0x3f000000,a1+0x2c=1,a1+0x28=0x92700000,a2+0x34=0,a2+0x38=0,a2+0x3c=0x40a00000 PPC_RETSEQ=fn_800D7A8C=0/1
// ppcdiff-run: PPC_POKE=a1+0=0,a1+4=0,a1+8=0,a1+0xc=0,a1+0x10=0,a1+0x18=0x42c80000,a1+0x1c=0x43480000,a1+0x20=0x3f000000,a1+0x24=0x3f000000,a1+0x2c=1,a1+0x28=0x92700000,a2+0x34=0,a2+0x38=0,a2+0x3c=0x40a00000 PPC_RETSEQ=fn_800D7A8C=0/0
// ppcdiff-run: PPC_POKE=a1+0=0,a1+4=0,a1+8=0,a1+0xc=0,a1+0x10=0,a1+0x18=0x42c80000,a1+0x1c=0x43480000,a1+0x20=0x3f000000,a1+0x24=0x3f000000,a1+0x2c=0,a1+0x28=0,a2+0x34=0,a2+0x38=0,a2+0x3c=0x41a00000
// ppcdiff-run: PPC_POKE=a1+0=0,a1+4=0,a1+8=0,a1+0xc=0,a1+0x10=0,a1+0x18=0x42c80000,a1+0x1c=0x43480000,a1+0x20=0x3f000000,a1+0x24=0x3f000000,a1+0x2c=0,a1+0x28=0,a2+0x34=0x40a00000,a2+0x38=0,a2+0x3c=0
// ppcdiff-run: PPC_POKE=a1+0=0,a1+4=0,a1+8=0,a1+0xc=0,a1+0x10=0,a1+0x18=0x42c80000,a1+0x1c=0x43480000,a1+0x20=0x3f000000,a1+0x24=0x3f000000,a1+0x2c=0,a1+0x28=0,a2+0x34=0,a2+0x38=0x40a00000,a2+0x3c=0x3f800000
// ppcdiff-run: PPC_POKE=a1+0=0,a1+4=0,a1+8=0,a1+0xc=0,a1+0x10=0,a1+0x18=0x42c80000,a1+0x1c=0x43480000,a1+0x20=0x3f000000,a1+0x24=0x3f000000,a1+0x2c=0,a1+0x28=0,a2+0x34=0,a2+0x38=0xc0a00000,a2+0x3c=0
// ppcdiff-run: PPC_POKE=a1+0=0,a1+4=0,a1+8=0,a1+0xc=0,a1+0x10=0,a1+0x18=0x42c80000,a1+0x1c=0x43480000,a1+0x20=0x3f000000,a1+0x24=0x3f000000,a1+0x2c=0,a1+0x28=0,a2+0x34=0,a2+0x38=0x40a00000,a2+0x3c=0
// ppcdiff-run: PPC_POKE=a1+0=0,a1+4=0,a1+8=0,a1+0xc=0,a1+0x10=0,a1+0x18=0x42c80000,a1+0x1c=0x43480000,a1+0x20=0x3f000000,a1+0x24=0x3f000000,a1+0x2c=0,a1+0x28=0,a2+0x34=0,a2+0x38=0,a2+0x3c=0,a1+0xc=0x447a0000
