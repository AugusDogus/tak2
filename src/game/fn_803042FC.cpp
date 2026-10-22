#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
struct M44 { F32 m[16]; };
extern "C" {
extern char* lbl_80405948;
extern const float lbl_80406F70;     // pi / 2
char* fn_802DCAB0(char*, int);
void fn_8000FBA0(M44*, M44*);        // out a1=16 in a2=16
float fn_8018D424(float);            // sinf
float fn_8018D25C(float);            // cosf
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
static inline void Ident(M44* m)
{
    for (int k = 0; k < 16; k++)
        m->m[k] = (k % 5 == 0) ? 1.0f : 0.0f;
}
// P = A * X, affine, every term computed (X is read from memory in the original: no folding of its zeros)
static inline void Mul(M44* P, const M44* A, const M44* X)
{
    const volatile F32* x = X->m;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            float s = A->m[i * 4 + 1] * x[4 + j] + A->m[i * 4] * x[j] + A->m[i * 4 + 2] * x[8 + j];
            if (i == 3)
                s = s + x[12 + j];
            P->m[i * 4 + j] = s;
        }
        P->m[i * 4 + 3] = i == 3 ? 1.0f : 0.0f;
    }
}
// P = A * RotX(s, c) with the rotation's zero entries folded away (x00 is its [0][0], read from memory)
static inline void MulRotX(M44* P, const M44* A, float s, float c, float x00)
{
    float ns = -s;
    for (int i = 0; i < 4; i++) {
        P->m[i * 4] = A->m[i * 4] * x00;
        P->m[i * 4 + 1] = A->m[i * 4 + 1] * c + Mulf(A->m[i * 4 + 2], ns);
        P->m[i * 4 + 2] = A->m[i * 4 + 1] * s + Mulf(A->m[i * 4 + 2], c);
        P->m[i * 4 + 3] = i == 3 ? 1.0f : 0.0f;
    }
}
// P = A * RotY(s, c), folded
static inline void MulRotY(M44* P, const M44* A, float s, float c)
{
    float ns = -s;
    for (int i = 0; i < 4; i++) {
        P->m[i * 4] = A->m[i * 4] * c + Mulf(A->m[i * 4 + 2], s);
        P->m[i * 4 + 1] = A->m[i * 4 + 1];
        P->m[i * 4 + 2] = A->m[i * 4] * ns + Mulf(A->m[i * 4 + 2], c);
        P->m[i * 4 + 3] = i == 3 ? 1.0f : 0.0f;
    }
}
// Projected-texture matrix of a water/reflection surface: RotX(90) * T(0.5, 0, 0.5) * S(sx, 1, sz) * T(camera offset rotated
// by -heading) * S(1/size) * RotY(angle) * T(scroll) * RotX(-90), stored at o+0 (16 floats).
extern "C" void fn_803042FC(char* o)
{
    if (F(char*, o, 0x4c) == 0)
        return;
    PORT_TEMP0(M44, A);
    PORT_TEMP0(M44, P);
    M44 X;
    Ident(&A);
    {
        float s = fn_8018D424(lbl_80406F70);
        float c = fn_8018D25C(lbl_80406F70);
        const volatile F32* a = A.m;
        float ns = -s;
        volatile float one = 1.0f;
        for (int i = 0; i < 4; i++) {
            float a0 = a[i * 4], a1 = a[i * 4 + 1], a2 = a[i * 4 + 2];
            P.m[i * 4] = a0 * one;
            P.m[i * 4 + 1] = a1 * c + Mulf(a2, ns);
            P.m[i * 4 + 2] = a1 * s + Mulf(a2, c);
            P.m[i * 4 + 3] = i == 3 ? 1.0f : 0.0f;
        }
    }
    fn_8000FBA0(&A, &P);
    char* cam = fn_802DCAB0(lbl_80405948, F(S32, F(char*, o, 0x4c), 8));
    char* cm = F(char*, cam, 0x8c) + 0x10;
    float dx = F(F32, cm, 0x30) - F(F32, o, 0x50), dy = F(F32, cm, 0x34) - F(F32, o, 0x54), dz = F(F32, cm, 0x38) - F(F32, o, 0x58);
    {
        float ang = -F(F32, F(char*, o, 0x4c), 0x178);
        float s = fn_8018D424(ang);
        float c = fn_8018D25C(ang);
        float rx = dx * c + Mulf(dz, s);
        float rz = dx * -s + Mulf(dz, c);
        dx = rx;
        dz = rz;
    }
    Ident(&X);
    X.m[12] = 0.5f;
    X.m[14] = 0.5f;
    Mul(&P, &A, &X);
    fn_8000FBA0(&A, &P);
    Ident(&X);
    X.m[0] = F(F32, F(char*, o, 0x4c), 0x15c);
    X.m[10] = F(F32, F(char*, o, 0x4c), 0x160);
    Mul(&P, &A, &X);
    fn_8000FBA0(&A, &P);
    Ident(&X);
    X.m[12] = dx;
    X.m[13] = dy;
    X.m[14] = dz;
    Mul(&P, &A, &X);
    fn_8000FBA0(&A, &P);
    {
        float k = 1.0f / F(F32, o, 0x78);
        Ident(&X);
        X.m[0] = k;
        X.m[5] = k;
        X.m[10] = k;
        Mul(&P, &A, &X);
        fn_8000FBA0(&A, &P);
    }
    {
        float s = fn_8018D424(F(F32, o, 0x68));
        float c = fn_8018D25C(F(F32, o, 0x68));
        MulRotY(&P, &A, s, c);
        fn_8000FBA0(&A, &P);
    }
    Ident(&X);
    X.m[12] = F(F32, o, 0x5c);
    X.m[13] = F(F32, o, 0x60);
    X.m[14] = F(F32, o, 0x64);
    Mul(&P, &A, &X);
    fn_8000FBA0(&A, &P);
    {
        float s = fn_8018D424(-lbl_80406F70);
        float c = fn_8018D25C(-lbl_80406F70);
        volatile float one = 1.0f;
        MulRotX(&P, &A, s, c, one);
        fn_8000FBA0(&A, &P);
    }
    for (int k = 0; k < 16; k++)
        F(F32, o, k * 4) = A.m[k];
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_802DCAB0=0x92610000 PPC_POKE=a1+0x4c=0x92600000,0x9261008c=0x92620000,0x9260015c=0x7f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_802DCAB0=0x92610000 PPC_POKE=a1+0x4c=0x92600000,0x9261008c=0x92620000,0x92600160=0xff800000,a1+0x78=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_802DCAB0=0x92610000 PPC_POKE=a1+0x4c=0x92600000,0x9261008c=0x92620000,0x92620040=0x7fc00000,0x92620048=0x7f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_802DCAB0=0x92610000 PPC_POKE=a1+0x4c=0x92600000,0x9261008c=0x92620000,a1+0x5c=0x7f800000,a1+0x64=0x7fc00000,0x9260015c=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_802DCAB0=0x92610000 PPC_POKE=a1+0x4c=0x92600000,0x9261008c=0x92620000,a1+0x68=0x7f800000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_802DCAB0=0x92610000 PPC_POKE=a1+0x4c=0x92600000,0x9261008c=0x92620000,0x92600178=0x7fc00000,a1+0x78=0x80000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x4c=0
// ppcdiff-run: PPC_FEWVALS=3
