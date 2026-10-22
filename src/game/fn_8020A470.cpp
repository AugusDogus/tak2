#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Obj30 { char pad[0x30]; VS8(a) VS8(b) VS4(c) virtual void Go(); };
extern "C" {
extern const F32 lbl_8037DCBC[];
extern const F32 lbl_8037DCC0[];
extern S32 lbl_803C5D1C[];
Vec3f fn_8023BF5C(void* actor, int node);
Vec3f fn_8023BE98(void* actor, int node);
void* fn_8023B9D0(void*, int);
void fn_802AF788(void*, F32*);  // out a2=16
void fn_8000FBA0(F32*, F32*);  // out a1=16 in a2=16
void fn_80250C5C(void*, int);
void fn_802083D0(void*, int, int);
float fn_8018D424(float);  // sinf
float fn_8018D25C(float);  // cosf
}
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
        volatile float m = X[13] * Y[4 + c];
        float t = m;
        t = X[12] * Y[c] + t;
        t = X[14] * Y[8 + c] + t;
        C[12 + c] = t + Y[12 + c];
    }
    C[15] = one;
}
static inline void RowM(F32* out, float x, float y, float z, const F32* N)
{
    volatile float a = y * N[3];
    float t = a;
    t = x * N[0] + t;
    out[0] = z * N[6] + t;
    volatile float b = y * N[4];
    t = b;
    t = x * N[1] + t;
    out[1] = z * N[7] + t;
    volatile float c = y * N[5];
    t = c;
    t = x * N[2] + t;
    out[2] = z * N[8] + t;
}
extern "C" void fn_8020A470(char* o)
{
    if (F(int, o, 0x250) == 0)
        return;
    char* node = F(char*, o, 0x3b8);
    if (node) {
        F32* M = (F32*)(o + 0x40);
        const F32* S = (const F32*)(node + 0x40);
        for (int i = 0; i < 9; i++)
            M[i] = S[i];
        float a = F(float, o, 0x3d0);
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        float zero = lbl_8037DCBC[0], one = lbl_8037DCC0[0];
        float m0 = M[0], m1 = M[1], m2 = M[2], m3 = M[3], m4 = M[4], m5 = M[5], m6 = M[6], m7 = M[7], m8 = M[8];
        volatile float v;
        float t;
        t = m2 * s; M[0] = m0 * c + t;
        v = m1 * one; t = v; t = m0 * zero + t; M[1] = m2 * zero + t;
        v = m1 * zero; t = v; t = m0 * -s + t; M[2] = m2 * c + t;
        v = m4 * zero; t = v; t = m3 * c + t; M[3] = m5 * s + t;
        v = m4 * one; t = v; t = m3 * zero + t; M[4] = m5 * zero + t;
        v = m4 * zero; t = v; t = m3 * -s + t; M[5] = m5 * c + t;
        v = m7 * zero; t = v; t = m6 * c + t; M[6] = m8 * s + t;
        v = m7 * one; t = v; t = m6 * zero + t; M[7] = m8 * zero + t;
        v = m7 * zero; t = v; t = m6 * -s + t; M[8] = m8 * c + t;
        float off[3];
        RowM(off, F(float, o, 0x3c4), F(float, o, 0x3c8), F(float, o, 0x3cc), M);
        Vec3f W;
        float blend = F(float, o, 0x3c0);
        if (blend == zero)
            W = fn_8023BF5C(F(char*, o, 0x3b8), F(unsigned char, o, 0x3bc));
        else if (blend == one)
            W = fn_8023BE98(F(char*, o, 0x3b8), F(unsigned char, o, 0x3bc));
        else {
            Vec3f p = fn_8023BF5C(F(char*, o, 0x3b8), F(unsigned char, o, 0x3bc));
            float k = F(float, o, 0x3c0);
            Vec3f q = fn_8023BE98(F(char*, o, 0x3b8), F(unsigned char, o, 0x3bc));
            Vec3f r = fn_8023BF5C(F(char*, o, 0x3b8), F(unsigned char, o, 0x3bc));
            Vec3f d(q.x - r.x, q.y - r.y, q.z - r.z);
            Vec3f sc(d.x * k, d.y * k, d.z * k);
            W = Vec3f(p.x + sc.x, p.y + sc.y, p.z + sc.z);
        }
        F(Vec3f, o, 0x34) = Vec3f(W.x + off[0], W.y + off[1], W.z + off[2]);
        if (F(int, o, 0x3d8) != 0) {
            void* x = fn_8023B9D0(F(char*, o, 0x3b8), F(unsigned char, o, 0x3bc));
            float Rm[16];
            fn_802AF788(x, Rm);
            const F32* N = (const F32*)(F(char*, o, 0x3b8) + 0x40);
            float Q[16];
            RowM(Q + 0, Rm[0], Rm[1], Rm[2], N);
            Q[3] = zero;
            RowM(Q + 4, Rm[4], Rm[5], Rm[6], N);
            Q[7] = zero;
            RowM(Q + 8, Rm[8], Rm[9], Rm[10], N);
            Q[11] = zero;
            RowM(Q + 12, Rm[12], Rm[13], Rm[14], N);
            Q[15] = one;
            float R[16];
            float P[16];
            float a1 = F(float, o, 0x3dc);
            float s1 = fn_8018D424(a1), c1 = fn_8018D25C(a1);
            R[0] = one; R[1] = zero; R[2] = zero; R[3] = zero;
            R[4] = zero; R[5] = c1; R[6] = s1; R[7] = zero;
            R[8] = zero; R[9] = -s1; R[10] = c1; R[11] = zero;
            R[12] = zero; R[13] = zero; R[14] = zero; R[15] = one;
            Mul4(P, R, Q, zero, one);
            fn_8000FBA0(Q, P);
            float a2 = F(float, o, 0x3e4);
            float s2 = fn_8018D424(a2), c2 = fn_8018D25C(a2);
            R[0] = c2; R[1] = s2; R[2] = zero; R[3] = zero;
            R[4] = -s2; R[5] = c2; R[6] = zero; R[7] = zero;
            R[8] = zero; R[9] = zero; R[10] = one; R[11] = zero;
            R[12] = zero; R[13] = zero; R[14] = zero; R[15] = one;
            Mul4(P, R, Q, zero, one);
            fn_8000FBA0(Q, P);
            float a3 = F(float, o, 0x3e0);
            float s3 = fn_8018D424(a3), c3 = fn_8018D25C(a3);
            R[0] = c3; R[1] = zero; R[2] = -s3; R[3] = zero;
            R[4] = zero; R[5] = one; R[6] = zero; R[7] = zero;
            R[8] = s3; R[9] = zero; R[10] = c3; R[11] = zero;
            R[12] = zero; R[13] = zero; R[14] = zero; R[15] = one;
            Mul4(P, R, Q, zero, one);
            fn_8000FBA0(Q, P);
            M[0] = Q[0]; M[1] = Q[1]; M[2] = Q[2];
            M[3] = Q[4]; M[4] = Q[5]; M[5] = Q[6];
            M[6] = Q[8]; M[7] = Q[9]; M[8] = Q[10];
        }
        Obj30* ob = (Obj30*)o;
        ob->Go();
        if ((F(int, F(char*, o, 0x3b8), 0) & lbl_803C5D1C[1]) == lbl_803C5D1C[0]) {
            F(Vec3f, o, 0x2a0) = F(Vec3f, F(char*, o, 0x3b8), 0x2a0);
            F(float, o, 0x2a4) = F(float, o, 0x2a4) + F(float, o, 0x3d0);
        }
    }
    fn_80250C5C(o, F(int, o, 0x248));
    fn_802083D0(o, 0, 0);
    F(int, o, 0x248) = 0;
}
