// ppcdiff: vfill=1 vstk=0   (the ground-height virtual fills the first word of its record)
// ppcdiff-run: PPC_ARGS=f1=0.5
// ppcdiff-run: PPC_ARGS=f1=5.0
// ppcdiff-run: PPC_ARGS=f1=-7.0
// ppcdiff-run: PPC_ARGS=f1=2000.0
// ppcdiff-run: PPC_ARGS=f1=-2000.0
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F68, lbl_80406F6C;   // pi, 2 pi
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
struct Body { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void Moved(); };
struct Ground { char pad[4]; VS1(a) virtual void Height(F32* out); };
struct State { char pad[4]; VS2(a) virtual void Enter(Vec3f* at, float ang); };
// Places the player of a ride component (s) at `pos` facing `ang`: heading (player+0x36c, wrapped to +-pi, reset to 0
// outside +-1000) and the yaw matrix player+0x40, the ride anchor player+0x34c = (pos.x, ground height - cfg+8,
// pos.z), the player position = anchor - (seat offset player+0x358 turned by the matrix), velocities cleared; the
// component remembers the anchor (s+0x5e4, y relative to s+0x5f0) and enters its state object s+0x314.
extern "C" void fn_8014DCC8(char* s, Vec3f* pos, float ang)
{
    float a = ang;
    if (OGt(ang, 1000.0f) || !OGe(ang, -1000.0f))
        a = 0.0f;
    float pi = lbl_80406F68;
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
    F(F32, F(GP(char), s, 0), 0x36c) = a;
    char* pl = F(GP(char), s, 0);
    float h = F(F32, pl, 0x36c);
    float sn = fn_8018D424(h);
    float cs = fn_8018D25C(h);
    F(F32, pl, 0x40) = cs;
    F(F32, pl, 0x48) = -sn;
    F(F32, pl, 0x44) = 0.0f;
    F(F32, pl, 0x4c) = 0.0f;
    F(F32, pl, 0x60) = cs;
    F(F32, pl, 0x50) = 1.0f;
    F(F32, pl, 0x58) = sn;
    F(F32, pl, 0x54) = 0.0f;
    F(F32, pl, 0x5c) = 0.0f;
    pl = F(GP(char), s, 0);
    F(U32, pl, 0x34) = F(U32, pos, 0);
    F(U32, pl, 0x38) = F(U32, pos, 4);
    F(U32, pl, 0x3c) = F(U32, pos, 8);
    ((Body*)F(GP(char), s, 0))->Moved();
    PORT_TEMP0(F32, rec[4]);
    ((Ground*)F(GP(char), F(GP(char), s, 0), 0x3d0))->Height(rec);
    char* cfg = F(GP(char), s, 8);
    pl = F(GP(char), s, 0);
    F(F32, pl, 0x34c) = pos->x;
    F(F32, pl, 0x354) = pos->z;
    F(F32, pl, 0x350) = rec[0] - F(F32, cfg, 8);
    pl = F(GP(char), s, 0);
    {
        const F32* R = &F(F32, pl, 0x40);
        float vx = F(F32, pl, 0x358), vy = F(F32, pl, 0x35c), vz = F(F32, pl, 0x360);
        float tz = vz * R[8] + (vx * R[2] + vy * R[5]);
        float tx = vz * R[6] + (vx * R[0] + vy * R[3]);
        float ty = vz * R[7] + (vx * R[1] + vy * R[4]);
        float x = F(F32, pl, 0x34c) - tx, z = F(F32, pl, 0x354) - tz, y = F(F32, pl, 0x350) - ty;
        F(F32, pl, 0x34) = x;
        F(F32, pl, 0x3c) = z;
        F(F32, pl, 0x38) = y;
    }
    pl = F(GP(char), s, 0);
    F(F32, pl, 0x64) = 0.0f;
    F(F32, pl, 0x6c) = 0.0f;
    F(F32, pl, 0x68) = 0.0f;
    pl = F(GP(char), s, 0);
    F(F32, pl, 0x70) = 0.0f;
    F(F32, pl, 0x78) = 0.0f;
    F(F32, pl, 0x74) = 0.0f;
    pl = F(GP(char), s, 0);
    F(U32, s, 0x5e4) = F(U32, pl, 0x34c);
    F(U32, s, 0x5e8) = F(U32, pl, 0x350);
    F(U32, s, 0x5ec) = F(U32, pl, 0x354);
    F(F32, s, 0x5e8) = rec[0] - F(F32, s, 0x5f0);
    F(S32, s, 0x5bc) = 0;
    F(GP(char), s, 0xb4) = s + 0x314;
    ((State*)(s + 0x314))->Enter((Vec3f*)(F(GP(char), s, 0) + 0x34c), ang);
}
