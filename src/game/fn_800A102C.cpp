// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_POKE=a1+0x370=0x3f800000,a1+0x374=0x3f800000,a1+0x378=0x3f800000
// ppcdiff-run: --sane PPC_POKE=a1+0x370=0x3f800000,a1+0x374=0x3f800000,a1+0x378=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x370=0x3f800000,a1+0x374=0x40000000,a1+0x378=0x3f800000
// ppcdiff-run: --sane PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_8000FBA0(F32* dst, F32* src);    // in a2=16   set a 4x4 matrix
}
// Apply an object's scale (+0x370) to its model matrix (4x4 at model +0x10): unless the scale is (1, 1, 1), the
// matrix is multiplied by the diagonal scale matrix and stored back.
extern "C" void fn_800A102C(char* o)
{
    float sx = F(F32, o, 0x370), sy = F(F32, o, 0x374), sz = F(F32, o, 0x378);
    if (sx == 1.0f && sy == 1.0f && sz == 1.0f) return;
    volatile float S[16];
    for (int i = 0; i < 16; i++) S[i] = 0.0f;
    S[0] = sx; S[5] = sy; S[10] = sz; S[15] = 1.0f;
    F32* m = (F32*)(F(GP(char), o, 0x80) + 0x10);
    PORT_TEMP0(F32, R[16]);
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 3; c++) {
            float v = m[r * 4 + 2] * S[8 + c] + (m[r * 4 + 0] * S[c] + m[r * 4 + 1] * S[4 + c]);
            if (r == 3) v = v + S[12 + c];
            R[r * 4 + c] = v;
        }
        R[r * 4 + 3] = (r == 3) ? 1.0f : 0.0f;
    }
    fn_8000FBA0(m, R);
}
