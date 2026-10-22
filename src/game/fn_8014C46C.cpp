#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
struct Body30 { char pad[0x30]; VS8(a) VS8(b) VS4(c) virtual void Slot20(); };
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// M = M * R (general term order of the original); the first element is passed in because the original folds the zeros
// of R differently there.
static inline void MulInto(char* m, const volatile F32* R, float first)
{
    float T[9];
    T[0] = first;
    for (int n = 1; n < 9; n++) {
        int i = n / 3, j = n % 3;
        T[n] = F(F32, m, (i * 3 + 2) * 4) * R[6 + j] + (F(F32, m, (i * 3) * 4) * R[j] + Mulf(F(F32, m, (i * 3 + 1) * 4), R[3 + j]));
    }
    for (int n = 0; n < 9; n++)
        F(F32, m, n * 4) = T[n];
}
// Player state: swing by `ang` about the grip. The player's matrix is pitch(ang) about x followed by the yaw
// (pl+0x36c), and the player is placed so that its grip offset (pl+0x358, body space) stays on the grip point
// (pl+0x34c); then the body's virtual slot 20.
extern "C" void fn_8014C46C(char* s, float ang)
{
    F(F32, s, 0x58c) = ang;
    char* pl = F(GP(char), s, 0);
    float sn = fn_8018D424(ang);
    float cs = fn_8018D25C(ang);
    F(F32, pl, 0x40) = 1.0f;
    F(F32, pl, 0x5c) = -sn;
    F(F32, pl, 0x60) = cs;
    F(F32, pl, 0x50) = cs;
    F(F32, pl, 0x44) = 0.0f;
    F(F32, pl, 0x48) = 0.0f;
    F(F32, pl, 0x4c) = 0.0f;
    F(F32, pl, 0x54) = sn;
    F(F32, pl, 0x58) = 0.0f;
    pl = F(GP(char), s, 0);
    float yaw = F(F32, pl, 0x36c);
    float sy = fn_8018D424(yaw);
    float cy = fn_8018D25C(yaw);
    F32 ys[9];
    ys[0] = cy; ys[4] = 1.0f; ys[7] = 0.0f; ys[1] = 0.0f; ys[2] = -sy; ys[8] = cy; ys[3] = 0.0f; ys[5] = 0.0f; ys[6] = sy;
    const volatile F32* Y = ys;
    float y0 = Y[0];
    MulInto(pl + 0x40, Y, F(F32, pl, 0x40) * y0 + Mulf(F(F32, pl, 0x48), sy));
    pl = F(GP(char), s, 0);
    const F32* M = &F(F32, pl, 0x40);
    float lx = F(F32, pl, 0x358), ly = F(F32, pl, 0x35c), lz = F(F32, pl, 0x360);
    volatile float w0 = lx * M[0] + Mulf(ly, M[3]);
    volatile float w1 = lx * M[1] + Mulf(ly, M[4]);
    volatile float w2 = lx * M[2] + Mulf(ly, M[5]);
    volatile float wxv = lz * M[6] + w0;
    volatile float wyv = lz * M[7] + w1;
    volatile float wzv = lz * M[8] + w2;
    float px = F(F32, pl, 0x34c) - wxv, pz = F(F32, pl, 0x354) - wzv, py = F(F32, pl, 0x350) - wyv;
    F(F32, pl, 0x34) = px;
    F(F32, pl, 0x3c) = pz;
    F(F32, pl, 0x38) = py;
    ((Body30*)F(GP(char), s, 0))->Slot20();
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=-1.2 PPC_POKE=a1+0=0x92600000,0x9260036c=0x401bfc4c,0x9260034c=0x3fad8e2d,0x92600350=0xbf34d266,0x92600354=0x3ec498eb,0x92600358=0x3f4635af,0x9260035c=0xbfcd9151,0x92600360=0x4032904e
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.0 PPC_POKE=a1+0=0x92600000,0x9260036c=0xc00cafd7,0x9260034c=0x401df614,0x92600350=0xc01aed32,0x92600354=0xbf39b3cd,0x92600358=0x3fbd680e,0x9260035c=0xbfbf2de3,0x92600360=0xbea33745
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.5 PPC_POKE=a1+0=0x92600000,0x9260036c=0xc0264291,0x9260034c=0xbf4efc19,0x92600350=0xbf9dd76a,0x92600354=0xbf60eac1,0x92600358=0x4022279b,0x9260035c=0x3fff0766,0x92600360=0x3fe3b76d
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0=0x92600000,0x9260036c=0x401a1ea6,0x9260034c=0xbe9d3218,0x92600350=0xc0030cc7,0x92600354=0x3eeaeed8,0x92600358=0x4033015c,0x9260035c=0xbe0256ba,0x92600360=0x4037e308
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0=0x92600000,0x9260036c=0xbf252dd7,0x9260034c=0xbf504200,0x92600350=0x3f4fce3c,0x92600354=0xbe34f78a,0x92600358=0x3ec6c5b2,0x9260035c=0x3fcbdc2b,0x92600360=0x400942df
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0=0x92600000,0x9260036c=0x3fd68f31,0x9260034c=0xbfdd88d8,0x92600350=0xc030566f,0x92600354=0x40218b55,0x92600358=0xc02a3993,0x9260035c=0xbf9f5eb5,0x92600360=0xbfacb5ae
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0=0x92600000,0x9260036c=0xc01400fa,0x9260034c=0xbf363ae0,0x92600350=0x3f0878bb,0x92600354=0xc01a16d9,0x92600358=0xbf9eb55d,0x9260035c=0x3f95c568,0x92600360=0xbf71d20e
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0=0x92600000,0x9260036c=0x3fc2cb91,0x9260034c=0xbf413c80,0x92600350=0xc0328ab9,0x92600354=0xbf523dd0,0x92600358=0x3f35422a,0x9260035c=0xc000aef0,0x92600360=0x3f85ddf1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0=0x92600000,0x9260036c=0xbff62e90,0x9260034c=0xbf7444ec,0x92600350=0xbfba3c66,0x92600354=0x3ffeb828,0x92600358=0xbf52ce9a,0x9260035c=0x3e03e415,0x92600360=0xc02dd38e
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=2.5 PPC_POKE=a1+0=0x92600000,0x9260036c=0x402c9854,0x9260034c=0x3fb0f01b,0x92600350=0x3f8fd439,0x92600354=0x3f5be6ed,0x92600358=0x403162db,0x9260035c=0xbfdf4f1b,0x92600360=0x40033156
