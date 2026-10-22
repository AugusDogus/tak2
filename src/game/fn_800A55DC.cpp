// ppcdiff-run: --sane PPC_POKE=a1+0x768=0x80000000
// ppcdiff-run: --sane PPC_POKE=a1+0x768=0xc0000000,a1+0x410=0,a1+0x414=0 PPC_RET=fn_8028A868=0x92300000
// ppcdiff-run: --sane PPC_POKE=a1+0x768=0xc0000000,a1+0x410=0,a1+0x414=0 PPC_RET=fn_8028A868=0
// ppcdiff-run: --sane PPC_POKE=a1+0x768=0xc0000000,a1+0x410=1,a1+0x414=0
// ppcdiff-run: --sane PPC_POKE=a1+0x768=0xc0000000,a1+0x410=0,a1+0x414=1
// ppcdiff-run: --sane PPC_POKE=a1+0x768=0xc0000000,a1+0x764=0,a1+0x410=0,a1+0x414=0
// ppcdiff-run: --sane PPC_POKE=a1+0x768=0x80000000 PPC_ARGS=f1=0.0
// ppcdiff-run: --sane PPC_POKE=a1+0x768=0x40000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern F32 lbl_80405084;                 // spring stiffness (swing)
extern F32 lbl_80405088;                 // spring damping (swing)
extern F32 lbl_8040508C;                 // spring stiffness (twist)
extern F32 lbl_80405090;                 // spring damping (twist)
float fn_8018CF54(float);                // sqrt
F32* fn_8028A868(void);                  // wind vector, if any
}
// Spring step of a dangling prop (o) over dt, only with flag 0x80000000 of +0x768 and a non-zero dt: each of the
// 2 x 2 joints (0x90 bytes per pair from +0x488) moves its swing and twist values from the previous state towards
// their targets with the two damped springs; the body's own sway (+0x570 position, +0x574 speed -> +0x568, +0x56c)
// uses the swing spring towards 0 plus, with flag 0x40000000, a wind push of +0x764 * wind speed * 0.4 (not while
// held, +0x410 / +0x414; without wind +0x764 is cleared).
extern "C" void fn_800A55DC(char* o, float dt)
{
    if (F(S32, o, 0x768) >= 0) return;
    if (dt == 0.0f) return;
    float k1 = lbl_80405084, nd1 = -lbl_80405088, k2 = lbl_8040508C, nd2 = -lbl_80405090;
    for (int a = 0; a <= 1; a++) {
        for (int b = 0; b < 2; b++) {
            char* p = o + 0x498 + a * 0x90 + b * 4;
            float pos = F(F32, p, 0x20), vel = F(F32, p, 0x28);
            float pos2 = F(F32, p, 0x30), vel2 = F(F32, p, 0x38);
            float nv = (k1 * (F(F32, p, 0x10) - pos) + nd1 * vel) * dt + vel;
            F(F32, p, -8) = nv;
            float nv2 = (k2 * (F(F32, p, 0x18) - pos2) + nd2 * vel2) * dt + vel2;
            F(F32, p, 8) = nv2;
            float np = nv * dt + pos;
            float np2 = nv2 * dt + pos2;
            F(F32, p, -0x10) = np;
            F(F32, p, 0) = np2;
        }
    }
    float acc = lbl_80405084 * -F(F32, o, 0x570);
    float damp = -lbl_80405088 * F(F32, o, 0x574);
    float wind = 0.0f;
    if ((F(U32, o, 0x768) & 0x40000000) && F(F32, o, 0x764) != 0.0f && F(S32, o, 0x410) == 0 && F(S32, o, 0x414) == 0) {
        F32* w = fn_8028A868();
        if (w != 0) {
            float wx = w[0], wy = w[1], wz = w[2];
            wind = F(F32, o, 0x764) * fn_8018CF54(wx * wx + wy * wy + wz * wz) * 0.4f;
        } else {
            F(F32, o, 0x764) = 0.0f;
        }
    }
    float v = (acc + damp + wind) * dt + F(F32, o, 0x574);
    float x = v * dt + F(F32, o, 0x570);
    F(F32, o, 0x56c) = v;
    F(F32, o, 0x568) = x;
}
