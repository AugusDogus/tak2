#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_VRET=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_8000FBA0=1 PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern F32 lbl_80384428[], lbl_8038442C[];   // 0.0f, 1.0f
void fn_802B0424(char*, char*, int, int);
void fn_802AE4D8(char* node, F32* out);               // out a2=16
void fn_802B0C60(F32* m, F32* q);                   // matrix -> quaternion + translation  in a1=16 out a2=7
void fn_8020F514(F32* a, F32* b, F32* out, float t);   // in a1=4 in a2=4 out a3=4
void fn_8020FC30(F32* a, F32* b, F32* out, float t);   // quaternion blend in a1=4,a2=3 out a3=4
void fn_8020FA64(F32* q, F32* m);                   // quaternion -> 4x4 matrix in a1=4 out a2=16
void fn_802AD030(char* a, char* node, F32* m, int i, int bit, Vec3f* scale);   // out a3=16 out a6=3
void fn_802AD2A8(char* node);
void fn_802AEC24(char* node, F32* m);                 // in a2=16
F32* fn_8000FBA0(F32* d, const F32* s);           // 4x4 matrix copy out a1=16 in a2=16
}

// o = a * b for affine 4x4 matrices (rows of 4 floats, last column 0,0,0,1; translation row 3).
#define MUL(o, a, b) do { \
    (o)[0] = (a)[0] * (b)[0] + (a)[1] * (b)[4] + (a)[2] * (b)[8]; \
    (o)[1] = (a)[0] * (b)[1] + (a)[1] * (b)[5] + (a)[2] * (b)[9]; \
    (o)[2] = (a)[0] * (b)[2] + (a)[1] * (b)[6] + (a)[2] * (b)[10]; \
    (o)[3] = zero; \
    (o)[4] = (a)[4] * (b)[0] + (a)[5] * (b)[4] + (a)[6] * (b)[8]; \
    (o)[5] = (a)[4] * (b)[1] + (a)[5] * (b)[5] + (a)[6] * (b)[9]; \
    (o)[6] = (a)[4] * (b)[2] + (a)[5] * (b)[6] + (a)[6] * (b)[10]; \
    (o)[7] = zero; \
    (o)[8] = (a)[8] * (b)[0] + (a)[9] * (b)[4] + (a)[10] * (b)[8]; \
    (o)[9] = (a)[8] * (b)[1] + (a)[9] * (b)[5] + (a)[10] * (b)[9]; \
    (o)[10] = (a)[8] * (b)[2] + (a)[9] * (b)[6] + (a)[10] * (b)[10]; \
    (o)[11] = zero; \
    (o)[12] = (a)[12] * (b)[0] + (a)[13] * (b)[4] + (a)[14] * (b)[8] + (b)[12]; \
    (o)[13] = (a)[12] * (b)[1] + (a)[13] * (b)[5] + (a)[14] * (b)[9] + (b)[13]; \
    (o)[14] = (a)[12] * (b)[2] + (a)[13] * (b)[6] + (a)[14] * (b)[10] + (b)[14]; \
    (o)[15] = one; \
} while (0)

static inline int IsIdentity(const F32* m, float zero, float one) {
    return m[0] == one && m[1] == zero && m[2] == zero && m[3] == zero && m[4] == zero && m[5] == one && m[6] == zero &&
           m[7] == zero && m[8] == zero && m[9] == zero && m[10] == one && m[11] == zero && m[12] == zero && m[13] == zero &&
           m[14] == zero && m[15] == one;
}
static inline void SetIdentity(F32* m, float zero, float one) {
    m[0] = one; m[1] = zero; m[2] = zero; m[3] = zero; m[4] = zero; m[5] = one; m[6] = zero; m[7] = zero;
    m[8] = zero; m[9] = zero; m[10] = one; m[11] = zero; m[12] = zero; m[13] = zero; m[14] = zero; m[15] = one;
}

// Blend the pose of the node list obj->0x14[idx] towards the rest pose by t = num / den (clamped to 0..1): nodes without
// a baked transform (+0xde == 0) are slerped from their matrix to identity; the others are re-evaluated (fn_802AE4D8 /
// fn_802AD030), their rotation blended and the scale and translation lerped, then set back with fn_802AEC24.
extern "C" void fn_802B0510(char* a0, char* obj, int a2, int num, int den, unsigned flags, int idx, int unused) {
    float zero = lbl_80384428[0];
    float one = lbl_8038442C[0];
    float t = (float)num / (float)den;
    if (!(t > zero)) t = zero;
    if (t > one) t = one;
    float it = one - t;
    fn_802B0424(a0, obj, idx, flags);
    char* n = F(char*, F(char*, obj, 0x14) + idx * 8, 4);
    while (n) {
        if (F(unsigned char, n, 0xde) == 0) {
            F32* M = (F32*)(n + 0x40);
            if (!IsIdentity(M, zero, one) && (F(unsigned, n, 0xdc) & 0x200000) == 0) {
                float Q0[8];
                float Q1[8];
                float Qi[4];
                float I[16];
                fn_802B0C60(M, Q0);
                SetIdentity(I, zero, one);
                fn_802B0C60(I, Q1);
                fn_8020F514(Q0, Q1, Qi, t);
                fn_8020FA64(Qi, M);
                fn_802AD2A8(n);
            }
        } else {
            float A[16];
            float B[16];
            float Q0[8];
            float Q1[8];
            float Qi[4];
            float R[16];
            float Sc[16];
            float O[16];
            fn_802AE4D8(n, A);
            fn_802B0C60(A, Q0);
            Vec3f v0 = Vec3f(A[0], A[1], A[2]);
            float l0 = v0.Length();
            Vec3f v1 = Vec3f(A[4], A[5], A[6]);
            float l1 = v1.Length();
            Vec3f v2 = Vec3f(A[8], A[9], A[10]);
            float l2 = v2.Length();
            Vec3f S0 = Vec3f(l0, l1, l2);
            Vec3f S1 = v0;
            if (F(int, n, 0xd4) != 0) {
                fn_802AD030(F(char*, n, 0xd4), n, (F32*)(n + 0x40), a2, (flags >> 4) & 1, &S1);
            } else {
                SetIdentity((F32*)(n + 0x40), zero, one);
                S1.x = one; S1.z = one; S1.y = one;
            }
            fn_802AE4D8(n, B);
            fn_802B0C60(B, Q1);
            fn_8020FC30(Q0, Q1, Qi, t);
            fn_8020FA64(Qi, R);
            Vec3f a = S0 * it;
            Vec3f b = S1 * t;
            Vec3f S = a + b;
            float tx = Q0[4] * it + Q1[4] * t;
            float ty = Q0[5] * it + Q1[5] * t;
            float tz = Q0[6] * it + Q1[6] * t;
            R[12] = tx; R[13] = ty; R[14] = tz;
            Sc[0] = S.x; Sc[5] = S.y; Sc[10] = S.z;
            Sc[1] = zero; Sc[2] = zero; Sc[3] = zero; Sc[4] = zero; Sc[6] = zero; Sc[7] = zero;
            Sc[8] = zero; Sc[9] = zero; Sc[11] = zero; Sc[12] = zero; Sc[13] = zero; Sc[14] = zero; Sc[15] = one;
            MUL(O, Sc, R);
            fn_8000FBA0(R, O);
            fn_802AEC24(n, R);
        }
        n = F(char*, n, 0xc4);
    }
}
