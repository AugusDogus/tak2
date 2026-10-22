#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern S32 lbl_80405BAC;                 // guard of the offset below
extern F32 lbl_803BF7A0[3];              // hang offset (0, -0.75, 0), initialised on first use
F32* fn_800AE47C(char*, float);                 // attach point of the swing object
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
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
// Player hanging from a swinging object (s+0xc): the player's matrix is the swing roll (object angle +0x488, sign by
// bit 0x40000000 of s+8) followed by the player's yaw, and the player hangs 0.75 below the attach point (kept at
// s+0x48) in that frame.
extern "C" void fn_80153FC4(char* s, float pf1)
{
    if (F(GP(char), s, 0xc) == 0)
        return;
    const F32* at = fn_800AE47C(F(GP(char), s, 0xc), pf1);
    F(U32, s, 0x48) = ((const U32*)at)[0];
    F(U32, s, 0x4c) = ((const U32*)at)[1];
    F(U32, s, 0x50) = ((const U32*)at)[2];
    float roll = F(F32, F(GP(char), s, 0xc), 0x488);
    if (!(F(U32, s, 8) & 0x40000000))
        roll = -roll;
    char* pl = F(GP(char), s, 0);
    float sr = fn_8018D424(roll);
    float cr = fn_8018D25C(roll);
    F(F32, pl, 0x40) = cr;
    F(F32, pl, 0x44) = sr;
    F(F32, pl, 0x4c) = -sr;
    F(F32, pl, 0x50) = cr;
    F(F32, pl, 0x48) = 0.0f;
    F(F32, pl, 0x54) = 0.0f;
    F(F32, pl, 0x58) = 0.0f;
    F(F32, pl, 0x5c) = 0.0f;
    F(F32, pl, 0x60) = 1.0f;
    pl = F(GP(char), s, 0);
    float yaw = F(F32, pl, 0x36c);
    float sy = fn_8018D424(yaw);
    float cy = fn_8018D25C(yaw);
    F32 ys[9];
    ys[0] = cy; ys[4] = 1.0f; ys[1] = 0.0f; ys[7] = 0.0f; ys[2] = -sy; ys[8] = cy; ys[3] = 0.0f; ys[5] = 0.0f; ys[6] = sy;
    const volatile F32* Y = ys;
    float y0 = Y[0];
    MulInto(pl + 0x40, Y, F(F32, pl, 0x40) * y0 + Mulf(F(F32, pl, 0x48), sy));
    if (lbl_80405BAC == 0) {
        lbl_803BF7A0[2] = 0.0f;
        lbl_803BF7A0[0] = 0.0f;
        lbl_803BF7A0[1] = -0.75f;
        lbl_80405BAC = 1;
    }
    pl = F(GP(char), s, 0);
    const F32* M = &F(F32, pl, 0x40);
    float ox = lbl_803BF7A0[0], oy = lbl_803BF7A0[1], oz = lbl_803BF7A0[2];
    volatile float w0 = ox * M[0] + Mulf(oy, M[3]);
    volatile float w1 = ox * M[1] + Mulf(oy, M[4]);
    volatile float w2 = ox * M[2] + Mulf(oy, M[5]);
    volatile float wxv = oz * M[6] + w0;
    volatile float wyv = oz * M[7] + w1;
    volatile float wzv = oz * M[8] + w2;
    float px = F(F32, s, 0x48) + wxv, pz = F(F32, s, 0x50) + wzv, py = F(F32, s, 0x4c) + wyv;
    F(F32, pl, 0x34) = px;
    F(F32, pl, 0x3c) = pz;
    F(F32, pl, 0x38) = py;
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0xc=0
// ppcdiff-run: PPC_RET=fn_800AE47C=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xc=0x92610000,a1+8=0x40000000,0x92610488=0x3f3419d9,0x9260036c=0xc0230aeb,0x80405BAC=0,0x803BF7A0=0x00000000,0x803BF7A4=0xbf400000,0x803BF7A8=0x00000000,0x92620000=0xbdd0ed2c,0x92620004=0xbfc0e2e7,0x92620008=0xbff83fd2
// ppcdiff-run: PPC_RET=fn_800AE47C=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xc=0x92610000,a1+8=0x40000001,0x92610488=0xbfc387b2,0x9260036c=0xbfcf0afa,0x80405BAC=1,0x803BF7A0=0xbf1df4f0,0x803BF7A4=0xbf400000,0x803BF7A8=0x3ebdc9cd,0x92620000=0xbfeb99ee,0x92620004=0xc09ce879,0x92620008=0x40143c82
// ppcdiff-run: PPC_RET=fn_800AE47C=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xc=0x92610000,a1+8=0x40000000,0x92610488=0xbfcfd38e,0x9260036c=0x4032117f,0x80405BAC=0,0x803BF7A0=0x00000000,0x803BF7A4=0xbf400000,0x803BF7A8=0x00000000,0x92620000=0xbf99a156,0x92620004=0x3f89c012,0x92620008=0x3efd3826
// ppcdiff-run: PPC_RET=fn_800AE47C=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xc=0x92610000,a1+8=0x40000001,0x92610488=0x3f39454c,0x9260036c=0x3f4657ae,0x80405BAC=1,0x803BF7A0=0xbf167a16,0x803BF7A4=0xbf400000,0x803BF7A8=0x3eb1c78a,0x92620000=0xc01961b3,0x92620004=0x4030acc2,0x92620008=0x4088eafa
// ppcdiff-run: PPC_RET=fn_800AE47C=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xc=0x92610000,a1+8=0x40000001,0x92610488=0x3f39cab5,0x9260036c=0x403fb59d,0x80405BAC=0,0x803BF7A0=0x00000000,0x803BF7A4=0xbf400000,0x803BF7A8=0x00000000,0x92620000=0x3fccaeeb,0x92620004=0xc07fb556,0x92620008=0x4091ae58
// ppcdiff-run: PPC_RET=fn_800AE47C=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xc=0x92610000,a1+8=0x40000001,0x92610488=0x3e9a5fad,0x9260036c=0xbfc01b09,0x80405BAC=1,0x803BF7A0=0x3e9212d4,0x803BF7A4=0xbf400000,0x803BF7A8=0xbf0ab061,0x92620000=0xbf9063c9,0x92620004=0xbf9841e0,0x92620008=0x407910a3
// ppcdiff-run: PPC_RET=fn_800AE47C=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xc=0x92610000,a1+8=0x40000000,0x92610488=0xbf272e7a,0x9260036c=0x3fe0d5c1,0x80405BAC=0,0x803BF7A0=0x00000000,0x803BF7A4=0xbf400000,0x803BF7A8=0x00000000,0x92620000=0xc068eeb6,0x92620004=0x4081e0be,0x92620008=0xbf4baeb9
// ppcdiff-run: PPC_RET=fn_800AE47C=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xc=0x92610000,a1+8=0x40000001,0x92610488=0xbf25d46b,0x9260036c=0xc0020bbb,0x80405BAC=1,0x803BF7A0=0xbdffc21e,0x803BF7A4=0xbf400000,0x803BF7A8=0xbc6a99ef,0x92620000=0xbfcbf1f9,0x92620004=0xbff5e3cd,0x92620008=0x3f12c903
// ppcdiff-run: PPC_RET=fn_800AE47C=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xc=0x92610000,a1+8=0x40000000,0x92610488=0xbf573c13,0x9260036c=0xbecb7e71,0x80405BAC=0,0x803BF7A0=0x00000000,0x803BF7A4=0xbf400000,0x803BF7A8=0x00000000,0x92620000=0xbfbe58d1,0x92620004=0x3fe7e086,0x92620008=0x404af820
// ppcdiff-run: PPC_RET=fn_800AE47C=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xc=0x92610000,a1+8=0x40000000,0x92610488=0xbf2410dd,0x9260036c=0x3fa14a9a,0x80405BAC=1,0x803BF7A0=0x3f3cf351,0x803BF7A4=0xbf400000,0x803BF7A8=0xbf669782,0x92620000=0xc08f995d,0x92620004=0xbf88ca00,0x92620008=0xbfdf1eec
// ppcdiff-run: PPC_RET=fn_800AE47C=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xc=0x92610000,a1+8=0x40000001,0x92610488=0xbfc7af9f,0x9260036c=0xbf63e6e9,0x80405BAC=0,0x803BF7A0=0x00000000,0x803BF7A4=0xbf400000,0x803BF7A8=0x00000000,0x92620000=0xc00b30e8,0x92620004=0xc07665f0,0x92620008=0x3f60b4bc
// ppcdiff-run: PPC_RET=fn_800AE47C=0x92620000 PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0=0x92600000,a1+0xc=0x92610000,a1+8=0x40000001,0x92610488=0xbfb69b9f,0x9260036c=0xc0074b0c,0x80405BAC=1,0x803BF7A0=0xbf7258bb,0x803BF7A4=0xbf400000,0x803BF7A8=0x3f5e7cf7,0x92620000=0x40817294,0x92620004=0xbf3af0b4,0x92620008=0xc01ef399
