// ppcdiff-run: PPC_RET=fn_801150AC=30
// ppcdiff-run: PPC_RET=fn_801150AC=0
// ppcdiff-run: PPC_RET=fn_801150AC=45 PPC_POKE=a1+0=0x92100000,0x921064b8=0x3f800000,0x9210036c=0x40a00000
// ppcdiff-run: PPC_RET=fn_801150AC=45 PPC_POKE=a1+0=0x92100000,0x921064b8=0x40a00000,0x9210036c=0xbf800000
// ppcdiff-run: PPC_RET=fn_801150AC=45 PPC_POKE=a1+0=0x92100000,0x921064b8=0x459c4000,0x9210036c=0
// ppcdiff-run: PPC_RET=fn_801150AC=45 PPC_POKE=a1+0=0x92100000,0x921064b8=0xc59c4000,0x9210036c=0
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_80406F68, lbl_80406F6C;   // pi, 2 pi
int fn_801150AC(char*, int);             // script argument as an int
float fn_801150D0(char*, int);           // script argument as a float
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
// Scripted "move to a spot beside the target" start of a player component (s; *s = player): arguments are a side
// offset, an unused value, a forward offset and a duration in frames (s+0x110 = frames / 30). The goal
// (player+0x64c8) is the target point (player+0x64bc) minus the offset turned by the target heading
// (player+0x64b8), at the player's own height; s+0x100 is the velocity to get there (y = 0) and s+0x10c the turn rate
// towards the target heading.
extern "C" void fn_80148234(char* s, int arg)
{
    float side = fn_801150D0(F(GP(char), s, 0), arg);
    fn_801150D0(F(GP(char), s, 0), arg);
    float fwd = fn_801150D0(F(GP(char), s, 0), arg);
    int frames = fn_801150AC(F(GP(char), s, 0), arg);
    char* pl = F(GP(char), s, 0);
    F(F32, s, 0x110) = (float)frames * 0.03333333507180214f;
    float h = F(F32, pl, 0x64b8);
    float sn = fn_8018D424(h);
    float cs = fn_8018D25C(h);
    volatile float zero = 0.0f;
    float y0 = zero;
    float tx = fwd * sn + (side * cs + y0 * zero);
    float tz = fwd * cs + (side * -sn + y0 * zero);
    pl = F(GP(char), s, 0);
    F(F32, pl, 0x64c8) = F(F32, pl, 0x64bc) - tx;
    F(F32, pl, 0x64d0) = F(F32, pl, 0x64c4) - tz;
    pl = F(GP(char), s, 0);
    F(F32, pl, 0x64cc) = F(F32, pl, 0x38);
    float inv = 1.0f / F(F32, s, 0x110);
    pl = F(GP(char), s, 0);
    float dx = F(F32, pl, 0x64c8) - F(F32, pl, 0x34), dz = F(F32, pl, 0x64d0) - F(F32, pl, 0x3c);
    F(F32, s, 0x100) = dx * inv;
    F(F32, s, 0x108) = dz * inv;
    F(F32, s, 0x104) = 0.0f;
    pl = F(GP(char), s, 0);
    float a = F(F32, pl, 0x64b8) - F(F32, pl, 0x36c);
    if (OGt(a, 1000.0f) || !OGe(a, -1000.0f))
        a = 0.0f;
    float pi = lbl_80406F68;
    float dur = F(F32, s, 0x110);
    if (!OGe(a, -pi)) {
        float two = lbl_80406F6C;
        do
            a = a + two;
        while (OLt(a, -pi));
    }
    if (!OLe(a, pi)) {
        float two = lbl_80406F6C;
        do
            a = a - two;
        while (OGt(a, pi));
    }
    F(F32, s, 0x114) = 0.0f;
    F(F32, s, 0x10c) = a / dur;
}
