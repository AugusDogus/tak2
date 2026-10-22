#include "port/types.h"
// ppcdiff-run: --sane PPC_RET=fn_80119BE8=1 PPC_POKE=a1+0x954=1
// ppcdiff-run: --sane PPC_RET=fn_80119BE8=0 PPC_POKE=a1+0x954=0
// ppcdiff-run: --sane PPC_RETF=fn_80119DF0=2000.0 PPC_POKE=a1+0x954=1
// ppcdiff-run: --sane PPC_RETF=fn_80119DF0=-2000.0 PPC_POKE=a1+0x954=1
// ppcdiff-run: --sane PPC_RETF=fn_80119DF0=10.0 PPC_POKE=a1+0x954=1
// ppcdiff-run: --sane PPC_RETF=fn_80119DF0=-10.0 PPC_POKE=a1+0x954=0
// ppcdiff-run: --sane PPC_RETF=fn_80119DF0=1.0 PPC_POKE=a1+0x954=1 PPC_AFTER=fn_80119D18:a2+0=0
// ppcdiff-run: --sane PPC_RETF=fn_80119DF0=1.0 PPC_POKE=a1+0x954=1 PPC_AFTER=fn_80119D18:a2+0=0x3f800000
#define F(T, p, off) PORT_F(T, p, off)
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
extern F32 lbl_80406F88;                 // degrees -> radians
int fn_80119BE8(char*, int);             // button held
void fn_80119D18(char*, F32*, F32*);     // out a2=1 a3=1   triggers
void fn_80119D54(void*, F32*, F32*); // out a2=1 a3=1   second stick
float fn_80119DF0(float, float);         // stick angle
float fn_80119E68(float, float);         // stick magnitude
}
// Reads the rider's controls (s; owner at +0, pad at owner +0x330) for stick (sx, sy): triggers into +0x9d8 /
// +0x9dc, the roll input +0x9e0 (buttons 0x11 / 0x12 as -1 / +1 plus the second stick's x), the steering angle
// +0x99c (minus the stick angle, 0 when out of range, wrapped to -pi..pi), the lean +0x9a0 (-sx * +0xa54 while
// +0x954 is set) and the throttle +0xa58; the lean gain +0xa54 resets to 60 degrees without throttle or +0x954.
extern "C" void fn_801772D8(char* s, float sx, float sy)
{
    fn_80119E68(sx, sy);
    float ang = fn_80119DF0(sx, sy);
    fn_80119D18(F(GP(char), F(GP(char), s, 0), 0x330), (F32*)(s + 0x9d8), (F32*)(s + 0x9dc));
    F(F32, s, 0x9e0) = 0.0f;
    if (fn_80119BE8(F(GP(char), F(GP(char), s, 0), 0x330), 0x11) != 0) F(F32, s, 0x9e0) -= 1.0f;
    if (fn_80119BE8(F(GP(char), F(GP(char), s, 0), 0x330), 0x12) != 0) F(F32, s, 0x9e0) += 1.0f;
    PORT_TEMP0(F32, rx);
    PORT_TEMP0(F32, ry);
    fn_80119D54(F(GP(char), F(GP(char), s, 0), 0x330), &rx, &ry);
    F(F32, s, 0x9e0) += rx;
    if (OGt(ang, 1000.0f) || !OGe(ang, -1000.0f)) ang = 0.0f;
    float pi = lbl_80406F68;
    if (!OGe(ang, -pi)) {
        do ang += lbl_80406F6C; while (OLt(ang, -pi));
    }
    if (!OLe(ang, pi)) {
        do ang -= lbl_80406F6C; while (OGt(ang, pi));
    }
    F(F32, s, 0x99c) = -ang;
    F(F32, s, 0x9a0) = F(S32, s, 0x954) != 0 ? -sx * F(F32, s, 0xa54) : 0.0f;
    float thr = F(F32, s, 0x9d8);
    F(F32, s, 0xa58) = thr;
    if (thr == 0.0f || F(S32, s, 0x954) == 0) F(F32, s, 0xa54) = lbl_80406F88 * 60.0f;
}
