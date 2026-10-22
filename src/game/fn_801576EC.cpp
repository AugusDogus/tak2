// ppcdiff: vfill=1 vstk=0
// ppcdiff-run: PPC_ARGS=f1=0.016
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100064=0,0x9210006c=0,0x92100068=0x3f800000
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100064=0,0x9210006c=0,0x92100068=0xbf800000
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100064=0,0x9210006c=0,0x92100068=0
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100064=0x40a00000,0x9210006c=0x3f800000,0x92100068=0xc0000000,a1+0x184=0xc2c80000,a1+0x14c=0
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100064=0x40a00000,0x9210006c=0x3f800000,0x92100068=0x40000000,a1+0x184=0x42c80000,a1+0x14c=0x42c80000
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F68, lbl_80406F88, lbl_80406F8C;   // pi, pi / 180, 180 / pi
extern F32 lbl_803D5278;                 // frame time
extern F32 lbl_80405C54;                 // forward acceleration of the last glide step
void fn_80152DE0(char* p, float dt);
float fn_80157604(char*, char*, float);  // lift coefficient for an angle of attack
float fn_8018C24C(float, float);         // atan2
float fn_8018CF54(float);                // sqrt
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
struct Probe { char pad[4]; VS1(a) virtual void Get(U32* out); };
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Glide flight step of a player component (s; *s = player, glider state s+0xf0): from the flight path angle and the
// glider's pitch (state+0x688) the lift coefficient (fn_80157604) and the induced drag (s+0x158 + lift^2 / s+0x15c)
// give forces proportional to speed^2; the vertical speed target (state+0x6cc, floor s+0x184; gravity s+0x178,
// scaled by s+0x188 while rising) and the horizontal speed target (state+0x6c4, floor s+0x14c) are stored with their
// response rates, then the common move step runs.
extern "C" void fn_801576EC(char* s, float dt)
{
    float pitch = F(F32, F(GP(char), s, 0xf0), 0x688);
    PORT_TEMP0(U32, rec[4]);
    F(GP(Probe), F(GP(char), s, 0), 0x3ec)->Get(rec);
    char* pl = F(GP(char), s, 0);
    float vx = F(F32, pl, 0x64), vy0 = F(F32, pl, 0x68), vz = F(F32, pl, 0x6c);
    float sq = Mulf(vx, vx) + Mulf(vy0, vy0) + Mulf(vz, vz);
    pl = F(GP(char), s, 0);
    float vy = F(F32, pl, 0x68);
    volatile float zz = F(F32, pl, 0x6c) * F(F32, pl, 0x6c);
    float hs = fn_8018CF54(F(F32, pl, 0x64) * F(F32, pl, 0x64) + zz);
    float ang;
    if (hs == 0.0f) {
        if (vy == 0.0f)
            ang = 0.0f;
        else if (!OLe(vy, 0.0f))
            ang = lbl_80406F68 * 0.5f;
        else
            ang = -lbl_80406F68 * 0.5f;
    } else {
        ang = fn_8018C24C(vy, hs);
    }
    float a = -Mulf(ang, lbl_80406F8C);
    float sn = fn_8018D424(Mulf(a, lbl_80406F88));
    float cs = fn_8018D25C(Mulf(a, lbl_80406F88));
    float q = fn_80157604(s, s + 0x190, a - Mulf(pitch, lbl_80406F8C));
    float c = F(F32, s, 0x158) + Mulf(q, q) / F(F32, s, 0x15c);
    pl = F(GP(char), s, 0);
    float vyy = F(F32, pl, 0x68);
    float drag = Mulf(c, sq);
    float lift = Mulf(Mulf(q, F(F32, s, 0x174)), sq);
    float step = lbl_803D5278;
    float k = 1.0f;
    if (!OLe(vyy, 0.0f))
        k = F(F32, s, 0x188);
    volatile float ds = drag * sn;
    float up = lift * cs + ds;
    volatile float grav = F(F32, s, 0x178) * k;
    volatile float acc = F(F32, s, 0x168) * up - grav;
    float nvy = acc * step + vyy;
    if (!OGe(nvy, F(F32, s, 0x184)))
        nvy = F(F32, s, 0x184);
    volatile float dc = drag * cs;
    volatile float fw = lift * sn - dc;
    char* gl = F(GP(char), s, 0xf0);
    F(F32, gl, 0x6cc) = nvy;
    F(F32, gl, 0x6d0) = F(F32, s, 0x144);
    pl = F(GP(char), s, 0);
    lbl_80405C54 = Mulf(F(F32, s, 0x168), fw);
    volatile float z2 = F(F32, pl, 0x6c) * F(F32, pl, 0x6c);
    float hs2 = fn_8018CF54(F(F32, pl, 0x64) * F(F32, pl, 0x64) + z2);
    volatile float sp0 = lbl_80405C54 * step + hs2;
    float sp = Mulf(F(F32, s, 0x190), step) * F(F32, s, 0x180) + sp0;
    if (!OGe(sp, F(F32, s, 0x14c)))
        sp = F(F32, s, 0x14c);
    gl = F(GP(char), s, 0xf0);
    F(F32, gl, 0x6c4) = sp;
    F(F32, gl, 0x6c8) = F(F32, s, 0x150);
    fn_80152DE0(s, dt);
}
