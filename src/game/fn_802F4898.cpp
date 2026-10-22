#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8038A4A8[];
void fn_8020CDD8(F32*);  // in a1=9 out a1=9
}
static inline void Mul33(F32* P, const F32* X, const F32* Y)
{
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            float t = X[r * 3 + 1] * Y[3 + c];
            t = X[r * 3] * Y[c] + t;
            P[r * 3 + c] = X[r * 3 + 2] * Y[6 + c] + t;
        }
    }
}
extern "C" void fn_802F4898(char* o, float dt)
{
    Vec3f dP = F(Vec3f, o, 0x50) * dt;
    Vec3f P(F(float, o, 0x20) + dP.x, F(float, o, 0x24) + dP.y, F(float, o, 0x28) + dP.z);
    F(Vec3f, o, 0x20) = P;
    float zero = lbl_8038A4A8[0];
    Vec3f W = F(Vec3f, o, 0xa4);
    float S[9];
    S[0] = zero;
    S[1] = W.z;
    S[2] = -W.y;
    S[3] = -W.z;
    S[4] = zero;
    S[5] = W.x;
    S[6] = W.y;
    S[7] = -W.x;
    S[8] = zero;
    F32* M = (F32*)(o + 0x2c);
    float T[9];
    Mul33(T, M, S);
    float Td[9];
    for (int i = 0; i < 9; i++)
        Td[i] = T[i] * dt;
    for (int i = 0; i < 9; i++)
        M[i] = M[i] + Td[i];
    char* A = F(char*, o, 4);
    float k = F(float, A, 0x14) * dt;
    Vec3f Fc = F(Vec3f, o, 0x68);
    Vec3f V(Fc.x * k + F(float, o, 0x50), Fc.y * k + F(float, o, 0x54), Fc.z * k + F(float, o, 0x58));
    F(Vec3f, o, 0x50) = V;
    Vec3f dW = F(Vec3f, o, 0x74) * dt;
    Vec3f L(F(float, o, 0x5c) + dW.x, F(float, o, 0x60) + dW.y, F(float, o, 0x64) + dW.z);
    F(Vec3f, o, 0x5c) = L;
    fn_8020CDD8(M);
    float Mt[9];
    Mt[0] = M[0];
    Mt[1] = M[3];
    Mt[2] = M[6];
    Mt[3] = M[1];
    Mt[4] = M[4];
    Mt[5] = M[7];
    Mt[6] = M[2];
    Mt[7] = M[5];
    Mt[8] = M[8];
    float Q[9];
    Mul33(Q, Mt, (F32*)(A + 0x3c));
    float Rm[9];
    Mul33(Rm, Q, M);
    for (int i = 0; i < 9; i++)
        F(float, o, 0x80 + i * 4) = Rm[i];
    Vec3f Lc = F(Vec3f, o, 0x5c);
    float x = Lc.y * Rm[3];
    x = Lc.x * Rm[0] + x;
    x = Lc.z * Rm[6] + x;
    float y = Lc.y * Rm[4];
    y = Lc.x * Rm[1] + y;
    y = Lc.z * Rm[7] + y;
    float z = Lc.y * Rm[5];
    z = Lc.x * Rm[2] + z;
    z = Lc.z * Rm[8] + z;
    Vec3f Wn(x, y, z);
    F(Vec3f, o, 0xa4) = Wn;
}
