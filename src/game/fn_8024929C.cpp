#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_801CD9DC=0,fn_802AF19C=0 PPC_POKE=a1+8=2,a1+0x3c=0x91410000,0x91400028=0x91420000
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_801CD9DC=0,fn_802AF19C=0 PPC_POKE=a1+8=2,a1+0x3c=0x91410000,0x91400028=0x91420000
// ppcdiff-run: PPC_RET=fn_801CD9DC=0,fn_802AF19C=1 PPC_POKE=a1+8=2,a1+0x3c=0x91410000,0x91400028=0x91420000
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_801CD9DC=0,fn_802AF19C=1 PPC_POKE=a1+8=2,a1+0x3c=0x91410000,0x91400028=0x91420000
// ppcdiff-run: PPC_RET=fn_801CD9DC=0x91400000,fn_802AF19C=0 PPC_POKE=a1+8=2,a1+0x3c=0x91410000,0x91400028=0x91420000
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_801CD9DC=0x91400000,fn_802AF19C=0 PPC_POKE=a1+8=2,a1+0x3c=0x91410000,0x91400028=0x91420000
// ppcdiff-run: PPC_RET=fn_801CD9DC=0x91400000,fn_802AF19C=1 PPC_POKE=a1+8=2,a1+0x3c=0x91410000,0x91400028=0x91420000
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_801CD9DC=0x91400000,fn_802AF19C=1 PPC_POKE=a1+8=2,a1+0x3c=0x91410000,0x91400028=0x91420000
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern S32 lbl_804056D4;
extern char lbl_80381028[];
extern char lbl_803808EC[];
extern const F32 lbl_803808F0[];
extern const F32 lbl_803808F4[];
char* fn_801CD9DC(int, int, int);
void fn_801CDA94(char*);
void fn_801CDB30(char*, int, char*);
void fn_801CDA84(int, char*);
char* fn_80190DEC(char* d, const char* s);
int fn_802AF19C(void* a, void* out, void* name);  // out a2=2
int fn_802AD9D8(void* a, int b);
float fn_8018D424(float);  // sinf
float fn_8018D25C(float);  // cosf
void fn_8000FBA0(F32*, F32*);  // out a1=16 in a2=16
int fn_8020E6CC(F32*, F32*);  // out a2=16
}
struct Node { char b[0x7c]; };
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
// Saves/restores the transform state (cached per id in a registry), then rebuilds the rotation matrix from the Euler angles.
extern "C" void fn_8024929C(char* o)
{
    char* snap = fn_801CD9DC(lbl_804056D4, F(int, o, 4), 0x58);
    if (!snap) {
        char* n = (char*)new Node;
        fn_801CDA94(n);
        F(int, n, 0x24) = 0;
        F(char*, n, 0x18) = lbl_80381028;
        F(int, n, 0x28) = 0;
        F(char*, n, 0x24) = o;
        fn_801CDB30(n, F(int, o, 4), lbl_803808EC);
        fn_801CDA84(lbl_804056D4, n);
        F(int, n, 0x24) = F(int, o, 8);
        char* arr = new char[F(int, o, 8) * 0x14];
        F(char*, n, 0x28) = arr;
        for (int i = 0; i < F(int, o, 8); i++) {
            char* e = F(char*, o, 0x3c) + i * 0x6c;
            F(int, arr, i * 0x14) = F(int, e, 4);
            F(float, arr, i * 0x14 + 4) = F(float, e, 0x54);
            F(float, arr, i * 0x14 + 8) = F(float, e, 0x5c);
            F(float, arr, i * 0x14 + 0xc) = F(float, e, 0x60);
            F(float, arr, i * 0x14 + 0x10) = F(float, e, 0x64);
        }
        F(float, n, 0x2c) = F(float, o, 0x40);
        F(float, n, 0x30) = F(float, o, 0x44);
        F(Vec3f, n, 0x38 - 4) = F(Vec3f, o, 0x48);
        F(int, n, 0x40) = F(int, o, 0x78);
        fn_80190DEC(n + 0x44, o + 0x7c);
        F(Vec3f, n, 0x54) = F(Vec3f, o, 0x8c);
        F(Vec3f, n, 0x60) = F(Vec3f, o, 0x98);
        F(Vec3f, n, 0x6c) = F(Vec3f, o, 0xe8);
        F(float, n, 0x78) = F(float, o, 0x178);
    } else {
        char* s = snap + 0x24;
        char* arr = F(char*, s, 4);
        for (int i = 0; i < F(int, o, 8); i++) {
            char* e = F(char*, o, 0x3c) + i * 0x6c;
            F(int, e, 4) = F(int, arr, i * 0x14);
            F(float, e, 0x54) = F(float, arr, i * 0x14 + 4);
            F(float, e, 0x5c) = F(float, arr, i * 0x14 + 8);
            F(float, e, 0x60) = F(float, arr, i * 0x14 + 0xc);
            F(float, e, 0x64) = F(float, arr, i * 0x14 + 0x10);
        }
        F(float, o, 0x40) = F(float, s, 8);
        F(float, o, 0x44) = F(float, s, 0xc);
        F(Vec3f, o, 0x48) = F(Vec3f, s, 0x10);
        F(int, o, 0x78) = F(int, s, 0x1c);
        fn_80190DEC(o + 0x7c, s + 0x20);
        F(Vec3f, o, 0x8c) = F(Vec3f, s, 0x30);
        F(Vec3f, o, 0x98) = F(Vec3f, s, 0x3c);
        F(Vec3f, o, 0xe8) = F(Vec3f, s, 0x48);
        F(float, o, 0x178) = F(float, s, 0x54);
    }
    float tmp[2];
    char* host = F(char*, F(char*, o, 0xc), 0);
    int found = fn_802AF19C(F(char*, host, 0xd0), tmp, o + 0x7c);
    F32* dst;
    if (found) {
        dst = (F32*)(o + 0xa8);
        F(int, o, 0xa4) = fn_802AD9D8(F(char*, F(char*, F(char*, o, 0xc), 0), 0xd0), ((unsigned char*)tmp)[0]);
    } else {
        dst = (F32*)(o + 0xf8);
        F(int, o, 0xa4) = found;
    }
    float zero = lbl_803808F4[0], one = lbl_803808F0[0];
    float a1 = F(float, o, 0x98), a2 = F(float, o, 0x9c), a3 = F(float, o, 0xa0);
    float s1 = fn_8018D424(a1);
    float c1 = fn_8018D25C(a1);
    float A[16];
    A[0] = one; A[1] = zero; A[2] = zero; A[3] = zero;
    A[4] = zero; A[5] = c1; A[6] = s1; A[7] = zero;
    A[8] = zero; A[9] = -s1; A[10] = c1; A[11] = zero;
    A[12] = zero; A[13] = zero; A[14] = zero; A[15] = one;
    float s2 = fn_8018D424(a2);
    float c2 = fn_8018D25C(a2);
    float B[16];
    B[0] = c2; B[1] = zero; B[2] = -s2; B[3] = zero;
    B[4] = zero; B[5] = one; B[6] = zero; B[7] = zero;
    B[8] = s2; B[9] = zero; B[10] = c2; B[11] = zero;
    B[12] = zero; B[13] = zero; B[14] = zero; B[15] = one;
    float s3 = fn_8018D424(a3);
    float c3 = fn_8018D25C(a3);
    float C[16];
    C[0] = c3; C[1] = s3; C[2] = zero; C[3] = zero;
    C[4] = -s3; C[5] = c3; C[6] = zero; C[7] = zero;
    C[8] = zero; C[9] = zero; C[10] = one; C[11] = zero;
    C[12] = zero; C[13] = zero; C[14] = zero; C[15] = one;
    float M1[16];
    Mul4(M1, A, B, zero, one);
    float E[16];
    fn_8000FBA0(E, M1);
    float M2[16];
    Mul4(M2, C, E, zero, one);
    fn_8000FBA0(dst, M2);
    F(Vec3f, dst, 0x30) = F(Vec3f, o, 0x8c);
    if (!found)
        fn_8020E6CC(dst, (F32*)(o + 0x138));
}
