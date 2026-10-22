#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80380858[];
extern const F32 lbl_8038085C[];
extern const F32 lbl_80380860[];
F32* fn_802AE24C(void*);
void fn_8000FBA0(F32*, F32*);
void fn_8020F088(F32* M, F32* rot, F32* tr, F32* e0, F32* e1, F32* e2, F32* e3, F32* e4, F32* e5);  // in a1=16 out a2=9 a3=3 a4=1 a5=1 a6=1 a7=1 a8=1 a9=1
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
static inline int Tiny(float x, float one)
{
    union { float f; int i; } u, k;
    u.f = x;
    k.f = one;
    unsigned e = ((unsigned)u.i >> 23) & 0xff;
    if (e != 0)
        return !((unsigned)(e + 0x7f) > (((unsigned)k.i >> 23) & 0xff));
    return 1;
}
extern "C" int fn_80240344(char* o, F32* outSum, F32* W, F32* N, F32* Q)
{
    float zero = lbl_80380858[0];
    float one = lbl_8038085C[0];
    char* q = F(char*, o, 0xc);
    const F32* Rb = F(const F32*, F(char*, q, 0), 0xd8);
    const F32* M3 = fn_802AE24C(F(char*, q, 0));
    float P[16];
    Mul4(P, Rb, M3, zero, one);
    float Q0[16];
    for (int i = 0; i < 16; i++)
        Q0[i] = P[i];
    const F32* G = F(const F32*, o, 0x10);
    float C3[16];
    Mul4(C3, Q0, G, zero, one);
    float D[16];
    fn_8000FBA0(D, C3);
    float T60[16];
    for (int i = 0; i < 16; i++)
        T60[i] = D[i];
    float M16[16];
    for (int i = 0; i < 16; i++)
        M16[i] = T60[i];
    float V[3];
    float e[6];
    fn_8020F088(M16, N, V, &e[0], &e[1], &e[2], &e[3], &e[4], &e[5]);
    if (Tiny(e[0], one) || Tiny(e[1], one) || Tiny(e[2], one))
        return 0;
    float inv0 = one / __builtin_fabsf(e[0]);
    float inv1 = one / __builtin_fabsf(e[1]);
    float inv2 = one / __builtin_fabsf(e[2]);
    float a = -e[3] * inv0;
    float b = (e[3] * e[5] - e[4]) * inv0;
    float c = -e[5] * inv1;
    float A[16];
    A[0] = inv0 * Rb[0]; A[1] = inv0 * Rb[1]; A[2] = inv0 * Rb[2]; A[3] = zero;
    float t;
    t = inv1 * Rb[4]; A[4] = a * Rb[0] + t;
    t = inv1 * Rb[5]; A[5] = a * Rb[1] + t;
    t = inv1 * Rb[6]; A[6] = a * Rb[2] + t;
    A[7] = zero;
    t = c * Rb[4]; t = b * Rb[0] + t; A[8] = inv2 * Rb[8] + t;
    t = c * Rb[5]; t = b * Rb[1] + t; A[9] = inv2 * Rb[9] + t;
    t = c * Rb[6]; t = b * Rb[2] + t; A[10] = inv2 * Rb[10] + t;
    A[11] = zero;
    A[12] = Rb[12]; A[13] = Rb[13]; A[14] = Rb[14]; A[15] = one;
    W[0] = inv0; W[1] = zero; W[2] = zero; W[3] = zero;
    W[4] = a; W[5] = inv1; W[6] = zero; W[7] = zero;
    W[8] = b; W[9] = c; W[10] = inv2; W[11] = zero;
    W[12] = zero; W[13] = zero; W[14] = zero; W[15] = one;
    fn_8000FBA0(W, A);
    float Z[9];
    for (int r = 0; r < 3; r++) {
        float t0, t1, t2;
        t0 = N[3 + r] * a;      t0 = N[r] * inv0 + t0;  Z[r * 3 + 0] = N[6 + r] * b + t0;
        t1 = N[3 + r] * inv1;   t1 = N[r] * zero + t1;  Z[r * 3 + 1] = N[6 + r] * c + t1;
        t2 = N[3 + r] * zero;   t2 = N[r] * zero + t2;  Z[r * 3 + 2] = N[6 + r] * inv2 + t2;
    }
    Q[0] = Z[0]; Q[1] = Z[1]; Q[2] = Z[2]; Q[3] = zero;
    Q[4] = Z[3]; Q[5] = Z[4]; Q[6] = Z[5]; Q[7] = zero;
    Q[8] = Z[6]; Q[9] = Z[7]; Q[10] = Z[8]; Q[11] = zero;
    float vx = -V[0], vy = -V[1], vz = -V[2];
    float u;
    u = vy * Z[3]; u = vx * Z[0] + u; Q[12] = vz * Z[6] + u;
    u = vy * Z[4]; u = vx * Z[1] + u; Q[13] = vz * Z[7] + u;
    u = vy * Z[5]; u = vx * Z[2] + u; Q[14] = vz * Z[8] + u;
    Q[15] = one;
    *outSum = ((__builtin_fabsf(e[0]) + __builtin_fabsf(e[1])) + __builtin_fabsf(e[2])) * lbl_80380860[0];
    return 1;
}
