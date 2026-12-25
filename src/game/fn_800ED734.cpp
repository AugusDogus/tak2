// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x15c=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1 PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1,a1+0x94=0 PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1,a1+0x94=0
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1,a1+0x94=0x40000000,a1+0x160=0,a1+0x164=0x3f800000,a1+0xa0=0,a1+0x2c=0x41200000,a1+0x9c=0x3f800000 PPC_ARGS=f1=1.0
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1,a1+0x94=0xc0000000,a1+0x160=0,a1+0x164=0x3f800000,a1+0xa0=0,a1+0x2c=0x41200000,a1+0x9c=0x3f800000 PPC_ARGS=f1=1.0
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1,a1+0x94=0x40000000,a1+0x160=0x41200000,a1+0x164=0x3f800000,a1+0xa0=0,a1+0x2c=0x41200000,a1+0x9c=0x3f800000 PPC_ARGS=f1=1.0
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1,a1+0x94=0x40000000,a1+0x160=0x447a0000,a1+0x164=0x3f800000,a1+0xa0=0,a1+0x2c=0x41200000,a1+0x9c=0x3f800000 PPC_ARGS=f1=1.0
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1,a1+0x94=0xc0000000,a1+0x160=0xc47a0000,a1+0x164=0x3f800000,a1+0xa0=0,a1+0x2c=0x41200000,a1+0x9c=0x3f800000 PPC_ARGS=f1=1.0
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=0
#include "port/types.h"
#include "math/vec.h"
struct Mat3 : Mtx33 {
    Vec3f operator*(const Vec3f& v) const {
        return Vec3f(v.x * m[0] + v.y * m[1] + v.z * m[2],
                     v.x * m[3] + v.y * m[4] + v.z * m[5],
                     v.x * m[6] + v.y * m[7] + v.z * m[8]);
    }
};
// Contact record of a wheel.
struct Hit {
    Vec3f pos;                           // +0x00
    Vec3f normal;                        // +0x0c
    Vec3f local;                         // +0x18
    F32 speed;                           // +0x24
    U8 kind;                             // +0x28
};
struct Wheel {
    char pad0[0x24]; F32 radius; F32 f28; F32 f2c; char pad30[0x40 - 0x30];
    F32 f40; U8 kind; char pad45[3]; GP(struct Body) body; char pad4c[0x58 - 0x4c];
    Mtx33 m58; Vec3f pos7c; Vec3f vel88; F32 speed; F32 angle; F32 hold; F32 fa0; char pada4[4];
    S32 fa8; S32 fac; Vec3f normalB0; GP(struct Surface) surface; char padc0[4]; S32 fc4; char padc8[0xd8 - 0xc8];
    Vec3f vd8; Vec3f ve4; Vec3f vf0; char padfc[0x114 - 0xfc]; Mtx33 m114; char pad138[0x140 - 0x138];
    F32 f140, f144, f148, f14c, f150, f154, f158; S32 driven; F32 torque; F32 drag;
    Mat3 rot;                            // +0x168
    Vec3f v18c; Vec3f v198; Vec3f v1a4; Vec3f v1b0; Vec3f v1bc; F32 side; char pad1cc[0x22c - 0x1cc]; GP(void) trail;
};
extern "C" {
extern const F32 lbl_80406F68;           // pi
extern const F32 lbl_80406F6C;           // 2 pi
void fn_80184CE0(Wheel*);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (!(a >= -lbl_80406F68)) a += lbl_80406F6C;
    while (!(a <= lbl_80406F68)) a -= lbl_80406F6C;
    return a;
}
// Spin update of a wheel (w) over dt. On the ground (+0x15c): a spinning wheel (|speed +0x94| > 0.001) is driven
// by the torque (+0x160) minus drag (+0x164 * speed) and rolling resistance (+0xa0, against the spin), scaled by
// +0x2c; if that would stop or reverse it while the torque is within the hold limit (+0x9c) it stops dead, else
// the speed changes and is limited to +-200. A resting wheel starts only when the torque exceeds the hold limit.
// The spin angle (+0x98) advances and is wrapped, and the wheel's pose is rebuilt (fn_80184CE0).
extern "C" void fn_800ED734(Wheel* w, float dt)
{
    if (w->driven) {
        if (w->speed < -0.001f || !(w->speed <= 0.001f)) {
            float a = w->torque - w->speed * w->drag;
            if (!(w->speed < 0.0f)) a -= w->fa0;
            else a += w->fa0;
            a = a * (w->f2c * dt);
            if (((w->speed >= 0.0f && a < -w->speed) || (w->speed <= 0.0f && !(a <= w->speed))) && !(w->torque <= -w->hold) && !(w->torque >= w->hold)) {
                w->speed = 0.0f;
            } else {
                w->speed += a;
                if (w->speed > 200.0f) w->speed = 200.0f;
                else if (!(w->speed >= -200.0f)) w->speed = -200.0f;
            }
        } else {
            float t = w->torque;
            if (t < -w->hold || !(t <= w->hold)) {
                if (!(t < 0.0f)) t -= w->fa0;
                else t += w->fa0;
                w->speed = w->f2c * t * dt;
            }
        }
    }
    w->angle += w->speed * dt;
    w->angle = WrapPi(w->angle);
    fn_80184CE0(w);
}
