#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0xfc=0xc0000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0xfc=0xc0000000,a1+0x144=0xc0800000,a1+0xcc=0xc0400000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0xfc=0xc0000000,a1+0x144=0xc0800000,a1+0xcc=0xc0700000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0xfc=0xc0000000,a1+0x144=0xc0800000,a1+0xcc=0xc0900000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0xfc=0xc0000000,a1+0x144=0xc0800000,a1+0xcc=0xbf000000
// ppcdiff-run: PPC_ARGS=a2=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0xfc=0xbf800000,a1+0x144=0xc0800000,a1+0xb4=8
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0xfc=0xbf800000,a1+0x144=0xc0800000,a1+0xb4=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0xfc=0xbf800000,a1+0x144=0xc0800000,a1+0xb4=0,a1+0xcc=0xc0400000 PPC_RET=fn_800F905C=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0xfc=0xbf800000,a1+0x144=0xc0800000,a1+0xb4=0,a1+0xcc=0xc0400000 PPC_RET=fn_800F905C=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0xfc=0xbf800000,a1+0x144=0xc0800000,a1+0xb4=0,a1+0xcc=0xc0700000 PPC_RET=fn_800F905C=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0xfc=0xbf800000,a1+0x144=0xc0800000,a1+0xb4=0,a1+0xcc=0xc0900000 PPC_RET=fn_800F905C=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0xfc=0xbf800000,a1+0x144=0xc0800000,a1+0xb4=0,a1+0xcc=0xbf000000 PPC_RET=fn_800F905C=0
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
void fn_800F647C(void*, F32*, float, float);   // in a1=3 out a2=1   (heading in degrees from a point to (x, z))
int fn_800F905C(char*, Vec3f*, Vec3f*, float, float);   // in a2=3 out a3=3
void fn_800FED0C(void*, int);
void fn_800FED44(char*, float);
void fn_801B74A0(Vec3f*, Vec3f*, float, float);   // in a1=3 out a2=3   (direction of a heading in degrees)
}
static inline float Fabs(float x)
{
    union { F32 f; U32 u; } v;
    v.f = x;
    v.u &= 0x7fffffff;
    return v.f;
}
// Rate from how far the current depth (cc) is past the limit d: |(|d| - |cc - d|) / d| * 1.6.
static inline float Rate(float cc, float d)
{
    return Fabs((Fabs(d) - Fabs(cc - d)) / d) * 1.600000023841858f;
}
// Camera/boom distance step of a follower (s): s+0xfc is the current offset (with s+0x100 = offset - 0.3 and
// s+0xf8 = offset + 0.7 kept beside it), s+0x144 the rest offset, s+0xcc the measured one, bit 0 of s+0x14 "moving".
// pull != 0: pull in towards -0.8 at a rate from the measured offset; pull == 0: let out towards the rest offset, unless
// the swept point (pos moved by the step along the heading to tgt) is blocked.
extern "C" void fn_800FED5C(char* s, int pull, Vec3f* pos, Vec3f* tgt, float dt)
{
    float k;
    if (pull != 0) {
        if (OGe(F(F32, s, 0xfc), -0.800000011920929f))
            goto stop;
        fn_800FED0C(s, 1);
        float d = F(F32, s, 0x144);
        float cc = F(F32, s, 0xcc);
        if (!OLe(cc, d * 0.75f)) {
            k = Rate(cc, d);
            if (!OGe(k, 0.5f))
                k = 0.5f;
            else if (!OLe(k, 1.600000023841858f))
                k = 1.600000023841858f;
            fn_800FED44(s, 2.0f);
        } else {
            k = 1.600000023841858f;
            fn_800FED44(s, 6.0f);
        }
        F(S32, s, 0x14) |= 1;
        cc = F(F32, s, 0xcc);
        if (!OLe(cc, F(F32, s, 0xfc)))
            F(F32, s, 0xfc) = cc;
        float fc = k * dt + F(F32, s, 0xfc);
        F(F32, s, 0xfc) = fc;
        if (!OLe(fc, -0.800000011920929f))
            F(F32, s, 0xfc) = -0.800000011920929f;
    } else {
        float d = F(F32, s, 0x144);
        if (OLe(F(F32, s, 0xfc), d))
            goto stop;
        if (F(S32, s, 0xb4) & 8) {
            F(S32, s, 0x14) &= ~1;
            F(F32, s, 0xf8) = d + 0.699999988079071f;
            F(F32, s, 0x100) = d + -0.30000001192092896f;
            F(F32, s, 0xfc) = d;
            return;
        }
        float cc = F(F32, s, 0xcc);
        if (!OLe(cc, d * 0.6000000238418579f)) {
            k = Rate(cc, d);
            if (!OGe(k, 1.0f))
                k = 1.0f;
            else if (!OLe(k, 1.600000023841858f))
                k = 1.600000023841858f;
        } else {
            k = 1.600000023841858f;
            fn_800FED44(s, 29.0f);
        }
        PORT_TEMP(Vec3f, p)(pos->x, pos->y, pos->z);
        PORT_TEMP0(Vec3f, to);
        PORT_TEMP0(Vec3f, hit);
        PORT_TEMP0(F32, yaw);
        float step = -(k * dt);
        fn_800F647C(pos, &yaw, tgt->x, tgt->z);
        fn_801B74A0(&p, &to, yaw, step);
        to.y = pos->y;
        if (fn_800F905C(s, &to, &hit, F(F32, s, 0x150), 4.0f) == 1)
            return;
        F(S32, s, 0x14) &= ~1;
        float fc = F(F32, s, 0xfc) + step;
        d = F(F32, s, 0x144);
        F(F32, s, 0xfc) = fc;
        if (!OGe(fc, d))
            F(F32, s, 0xfc) = d;
    }
    goto tail;
stop:
    F(S32, s, 0x14) &= ~1;
tail:
    {
        float fc = F(F32, s, 0xfc);
        F(F32, s, 0x100) = fc + -0.30000001192092896f;
        F(F32, s, 0xf8) = fc + 0.699999988079071f;
    }
}
