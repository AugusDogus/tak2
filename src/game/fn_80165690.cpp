#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct M44 { F32 m[16]; };
extern "C" {
extern GP(char) lbl_80404F64;            // game globals
extern GP(char) lbl_80404EDC;            // HUD / session
void fn_8000FBA0(F32*, M44*);            // set matrix; in a2=16
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
// In level 0x29 the carried item's model (owner at s+0 -> model +0x80, matrix at +0x10) is scaled by a factor that
// depends on the selected item (HUD +0xf4): the model matrix is pre-multiplied by a uniform scale matrix.
extern "C" void fn_80165690(char* s)
{
    if (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) != 0x29)
        return;
    float k;
    switch (F(S32, lbl_80404EDC, 0xf4)) {
    case 2:
        k = 1.2f;
        break;
    case 3:
    case 8:
        k = 0.8f;
        break;
    case 4:
    case 5:
    case 6:
        k = 1.1f;
        break;
    case 7:
        k = 0.6f;
        break;
    default:
        return;
    }
    F32* M = (F32*)(F(GP(char), F(GP(char), s, 0), 0x80) + 0x10);
    F32 ss[16];
    for (int i = 0; i < 16; i++)
        ss[i] = 0.0f;
    ss[0] = k;
    ss[5] = k;
    ss[10] = k;
    ss[15] = 1.0f;
    // the original multiplies with the stored scale matrix (zeros not folded)
    const volatile F32* S = ss;
    PORT_TEMP0(M44, R);
    float m00 = M[0], m01 = M[1], m02 = M[2], m10 = M[4], m11 = M[5], m12 = M[6], m20 = M[8], m21 = M[9], m22 = M[10];
    float t0 = M[12], t1 = M[13], t2 = M[14];
    for (int i = 0; i < 4; i++) {
        float a = S[i * 4], b = S[i * 4 + 1], c = S[i * 4 + 2];
        float x = c * m20 + (a * m00 + Mulf(b, m10));
        float y = c * m21 + (a * m01 + Mulf(b, m11));
        float z = c * m22 + (a * m02 + Mulf(b, m12));
        if (i == 3) {
            x = x + t0;
            y = y + t1;
            z = z + t2;
        }
        R.m[i * 4] = x;
        R.m[i * 4 + 1] = y;
        R.m[i * 4 + 2] = z;
        R.m[i * 4 + 3] = i == 3 ? 1.0f : 0.0f;
    }
    fn_8000FBA0(M, &R);
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=1,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=2,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=3,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=4,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=5,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=6,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=7,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=8,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=0x29,0x80404EDC=0x92620000,0x926200f4=9,a1+0=0x92630000,0x92630080=0x92640000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404F64=0x92600000,0x926003a0=0x92610000,0x92610004=3,0x80404EDC=0x92620000,0x926200f4=10,a1+0=0x92630000,0x92630080=0x92640000
