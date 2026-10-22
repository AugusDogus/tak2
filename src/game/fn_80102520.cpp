// ppcdiff-run: PPC_POKE=a1+0xb0=0
// ppcdiff-run: PPC_POKE=a1+0xb0=1
// ppcdiff-run: PPC_POKE=a1+0xb0=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_POKE=a1+0xb0=0,a1+0x20=0x3f800000,a1+0x24=0x40000000,a1+0x28=0x40400000,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0x40400000,a1+0x2c=0x3f800000,a1+0x30=0x40000000,a1+0x34=0x40400000,a1+0x48=0x3f800000,a1+0x4c=0x40000000,a1+0x50=0x40400000
// ppcdiff-run: PPC_POKE=a1+0xb0=0,a1+0x20=0x3f800000,a1+0x24=0x40000000,a1+0x28=0x40400000,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0x40400000,a1+0x2c=0x41200000,a1+0x30=0x40000000,a1+0x34=0x40400000,a1+0x48=0x3f800000,a1+0x4c=0x40000000,a1+0x50=0x40400000
// ppcdiff-run: PPC_POKE=a1+0xb0=0,a1+0x20=0x41200000,a1+0x24=0x40000000,a1+0x28=0x40400000,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0x40400000,a1+0x2c=0x3f800000,a1+0x30=0x40000000,a1+0x34=0x40400000,a1+0x48=0x3f800000,a1+0x4c=0x40000000,a1+0x50=0x40400000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D5278;                 // frame time
float fn_8018CF54(float);                // sqrt
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// One point of the pair: snap to the goal when within 0.5 of it, else advance by its velocity.
static inline int Step(char* s, int cur, int goal, int vel)
{
    float dy = F(F32, s, cur + 4) - F(F32, s, goal + 4), dz = F(F32, s, cur + 8) - F(F32, s, goal + 8), dx = F(F32, s, cur) - F(F32, s, goal);
    if (!OGe(fn_8018CF54(Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz)), 0.5f)) {
        U32 wx = F(U32, s, goal), wz = F(U32, s, goal + 8), wy = F(U32, s, goal + 4);
        F(U32, s, cur) = wx;
        F(U32, s, cur + 8) = wz;
        F(U32, s, cur + 4) = wy;
        return 1;
    }
    float dt = lbl_803D5278;
    float mz = Mulf(F(F32, s, vel + 8), dt), my = Mulf(F(F32, s, vel + 4), dt), mx = Mulf(F(F32, s, vel), dt);
    float x = F(F32, s, cur) + mx, y = F(F32, s, cur + 4) + my, z = F(F32, s, cur + 8) + mz;
    F(F32, s, cur) = x;
    F(F32, s, cur + 8) = z;
    F(F32, s, cur + 4) = y;
    return 0;
}
// Camera transition step (s): the eye (s+0x20) and the look-at point (s+0x2c) each move with their velocity
// (s+0xa4, s+0x98) towards their goals (s+0x3c, s+0x48) and snap when within 0.5; s+0xb0 is set once both arrived.
extern "C" void fn_80102520(char* s)
{
    if (F(S32, s, 0xb0) != 0)
        return;
    int a = Step(s, 0x20, 0x3c, 0xa4);
    int b = Step(s, 0x2c, 0x48, 0x98);
    if (a != 0 && b != 0)
        F(S32, s, 0xb0) = 1;
}
