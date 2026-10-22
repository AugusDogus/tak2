#include "port/types.h"
// ppcdiff-plain: off random item count (unsigned, up to 2^32) never finishes inside the step limit; the steered run walks two items with random matrices
// ppcdiff-run: PPC_POKE=a1+0x160=0x91300000,0x9130000c=2,a1+0x164=0x91310000,0x91310000=0x91320000,0x91310004=0x91320000,0x913200d8=0x91330000,0x91300008=0x91340000,a1+0x80=0x91350000,a1+0x168=0x91360000
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80380A6C[];
extern const F32 lbl_80380A70[];
void fn_8000FBA0(F32*, F32*);
}
// Affine 4x4 product with the original's term order (middle term first).
static inline void Mul4(F32* C, const F32* X, const F32* Y, float zero, float one)
{
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            volatile float m = X[r * 4 + 1] * Y[4 + c];
            float t = m;
            t = X[r * 4] * Y[c] + t;
            C[r * 4 + c] = X[r * 4 + 2] * Y[8 + c] + t;
        }
        C[r * 4 + 3] = zero;
    }
    for (int c = 0; c < 3; c++) {
        float t = X[13] * Y[4 + c];
        t = X[12] * Y[c] + t;
        t = X[14] * Y[8 + c] + t;
        C[12 + c] = t + Y[12 + c];
    }
    C[15] = one;
}
extern "C" void fn_80251F14(char* o)
{
    if (!F(char*, o, 0x160))
        return;
    float zero = lbl_80380A6C[0];
    float one = lbl_80380A70[0];
    int off = 0;
    int voff = 0;
    for (unsigned i = 0; i < F(unsigned, F(char*, o, 0x160), 0xc);) {
        float D[16];
        float C[16];
        char* item = F(char*, F(char*, o, 0x164), i * 4);
        i++;
        const F32* A = (const F32*)item;
        const F32* B = F(const F32*, item, 0xd8);
        Mul4(C, B, A, zero, one);
        fn_8000FBA0(D, C);
        const F32* M = (const F32*)(F(char*, o, 0x80) + 0x10);
        Mul4(C, D, M, zero, one);
        fn_8000FBA0(D, C);
        char* dst = F(char*, F(char*, o, 0x160), 8) + off;
        F32* g = (F32*)(dst + 0x2c);
        g[0] = D[0]; g[1] = D[1]; g[2] = D[2];
        g[3] = D[4]; g[4] = D[5]; g[5] = D[6];
        g[6] = D[8]; g[7] = D[9]; g[8] = D[10];
        F(float, dst, 0x50) = D[12];
        F(float, dst, 0x54) = D[13];
        F(float, dst, 0x58) = D[14];
        char* vp = F(char*, o, 0x168) + voff;
        float vx = F(float, vp, 0), vy = F(float, vp, 4), vz = F(float, vp, 8);
        float wx = vy * g[3];
        wx = vx * g[0] + wx;
        wx = vz * g[6] + wx;
        float wy = vy * g[4];
        wy = vx * g[1] + wy;
        wy = vz * g[7] + wy;
        float wz = vy * g[5];
        wz = vx * g[2] + wz;
        wz = vz * g[8] + wz;
        F(float, dst, 0x50) = F(float, dst, 0x50) + wx;
        F(float, dst, 0x54) = F(float, dst, 0x54) + wy;
        F(float, dst, 0x58) = F(float, dst, 0x58) + wz;
        off += 0x5c;
        voff += 0xc;
    }
}
