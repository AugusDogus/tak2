// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x884=0x42c80000 PPC_RETF=fn_801CDFCC=0.25
// ppcdiff-run: --sane PPC_POKE=a1+0x884=0x3a83126f
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern S32 lbl_80405F88;                 // random seed
void fn_800B5820(char*, Vec3f*);         // in a2=3   aim at a point
float fn_8018CF54(float);                // sqrt
float fn_801CDFCC(S32* seed, float lo, float hi);   // random float in a range
}
// Heads the creature (s) towards its wander target (+0xa90): the target is aimed at, and when it is closer than
// +0x884 the heading gets a random offset of up to pi * (1 - distance / +0x884). Movement: speed +0x888 at the
// heading +0x984 + offset, turn rate 0.1, walking (+0xa28), not stopped (+0xa20, +0xa24).
extern "C" void fn_800D6B70(char* s)
{
    float dx = F(F32, s, 0xa90) - F(F32, s, 0x34), dy = F(F32, s, 0xa94) - F(F32, s, 0x38), dz = F(F32, s, 0xa98) - F(F32, s, 0x3c);
    Vec3f t = F(Vec3f, s, 0xa90);
    fn_800B5820(s, &t);
    float len = fn_8018CF54(dx * dx + dy * dy + dz * dz);
    float off = 0.0f;
    if (!OGe(len, F(F32, s, 0x884))) {
        float len2 = fn_8018CF54(dx * dx + dy * dy + dz * dz);
        float f = (F(F32, s, 0x884) - len2) / F(F32, s, 0x884);
        off = fn_801CDFCC(&lbl_80405F88, -f, f) * lbl_80406F68;
    }
    F(F32, s, 0xa30) = F(F32, s, 0x984) + off;
    F(F32, s, 0xa2c) = F(F32, s, 0x888);
    F(F32, s, 0xa34) = 0.1f;
    F(S32, s, 0xa28) = 1;
    F(S32, s, 0xa20) = 0;
    F(S32, s, 0xa24) = 0;
}
