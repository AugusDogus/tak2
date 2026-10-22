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
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
float fn_8018C24C(float, float);         // atan2f
float fn_8018D424(float);                // sin
F32* fn_8028A884(void);                  // wind vector, if any
}
// Wind sway seed of a dangling prop (s): +0x764 is cleared (and flag 0x40000000 of +0x768) and, with wind, set to
// the sine of the wind heading relative to the prop's heading (+0x43c), pushed to at least 0.1 in magnitude.
extern "C" void fn_800A29D0(char* s)
{
    F(F32, s, 0x764) = 0.0f;
    F(U32, s, 0x768) &= ~0x40000000u;
    F32* w = fn_8028A884();
    if (w == 0) return;
    float wx = w[0], wz = w[2];
    float yaw;
    if (wz == 0.0f) {
        if (wx == 0.0f) yaw = 0.0f;
        else if (!OLe(wx, 0.0f)) yaw = lbl_80406F68 * 0.5f;
        else yaw = -lbl_80406F68 * 0.5f;
    } else {
        yaw = fn_8018C24C(wx, wz);
    }
    float e = yaw - F(F32, s, 0x43c);
    if (OGt(e, 1000.0f) || !OGe(e, -1000.0f)) e = 0.0f;
    float pi = lbl_80406F68;
    if (!OGe(e, -pi)) {
        do e += lbl_80406F6C; while (OLt(e, -pi));
    }
    if (!OLe(e, pi)) {
        do e -= lbl_80406F6C; while (OGt(e, pi));
    }
    float v = fn_8018D424(e);
    F(F32, s, 0x764) = v;
    float r;
    if (!OGe(v, 0.0f)) {
        r = -0.1f;
        if (!OGe(v, -0.1f)) r = v;
    } else {
        r = 0.1f;
        if (!OLe(v, 0.1f)) r = v;
    }
    F(F32, s, 0x764) = r;
}
