#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80380A5C[];
extern const F32 lbl_80380A60[];
extern const F32 lbl_80380A64[];
void fn_8000FBA0(F32*, F32*);  // out a1=16 in a2=16
}
static inline void Mul4(F32* C, const F32* X, const F32* Y, float zero, float one)
{
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            float t = X[r * 4 + 1] * Y[4 + c];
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
extern "C" int fn_8025155C(char* o, char* node, Vec3f* pr)
{
    char* L = F(char*, o, 0x160);
    if (!L)
        return 0;
    if (!(F(unsigned, o, 0x170) < F(unsigned, L, 0xc)))
        return 0;
    Vec3f A;
    Vec3f B;
    if (pr) {
        A = pr[0];
        B = pr[1];
    } else {
        char* d = F(char*, node, 0xd8);
        A = F(Vec3f, d, 0xd0);
        B = F(Vec3f, d, 0xdc);
    }
    Vec3f S(A.x + B.x, A.y + B.y, A.z + B.z);
    float K = lbl_80380A5C[0];
    Vec3f Cn(S.x * K, S.y * K, S.z * K);
    Vec3f E(B.x - Cn.x, B.y - Cn.y, B.z - Cn.z);
    Vec3f nE(-E.x, -E.y, -E.z);
    char* rec = F(char*, L, 8) + F(int, o, 0x170) * 0x5c;
    F(Vec3f, rec, 8) = nE;
    F(Vec3f, rec, 0x14) = E;
    F(float, rec, 0x20) = F(Vec3f, rec, 0x14).Length();
    float zero = lbl_80380A60[0];
    float one = lbl_80380A64[0];
    float Mc[16];
    float C1[16];
    float C2[16];
    Mul4(C1, F(F32*, node, 0xd8), (F32*)node, zero, one);
    fn_8000FBA0(Mc, C1);
    Mul4(C2, Mc, (F32*)(F(char*, o, 0x80) + 0x10), zero, one);
    fn_8000FBA0(Mc, C2);
    static const int kIdx[9] = { 0, 1, 2, 4, 5, 6, 8, 9, 10 };
    for (int k = 0; k < 9; k++)
        F(float, rec, 0x2c + k * 4) = Mc[kIdx[k]];
    Vec3f T(Mc[12], Mc[13], Mc[14]);
    F(Vec3f, rec, 0x50) = T;
    F32* R = (F32*)(rec + 0x2c);
    float x = Cn.y * R[3];
    x = Cn.x * R[0] + x;
    x = Cn.z * R[6] + x;
    float y = Cn.y * R[4];
    y = Cn.x * R[1] + y;
    y = Cn.z * R[7] + y;
    float z = Cn.y * R[5];
    z = Cn.x * R[2] + z;
    z = Cn.z * R[8] + z;
    Vec3f W(F(float, rec, 0x50) + x, F(float, rec, 0x54) + y, F(float, rec, 0x58) + z);
    F(Vec3f, rec, 0x50) = W;
    F(char*, F(char*, o, 0x164), F(int, o, 0x170) * 4) = node;
    F(Vec3f, F(char*, o, 0x168), F(int, o, 0x170) * 0xc) = Cn;
    F(int, o, 0x170) = F(int, o, 0x170) + 1;
    return 1;
}
