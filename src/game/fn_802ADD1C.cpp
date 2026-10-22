#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern F32 lbl_80384344[], lbl_80384348[];   // 1.0f, 0.0f
F32* fn_8000FBA0(F32* d, const F32* s);   // 4x4 matrix copy
char* fn_802AD9D8(char* skel, int idx);
void* fn_802AD9C0(char* o);   // takes the previous call's result, left in r3 (protoscan LEFTOVER, 2026-10-07)
void fn_8020F814(void* anim, F32* v);  // sample of an animation (3 floats) out a2=3 in a1=0
void fn_8020F138(F32* q);              // quaternion identity out a1=4
void fn_8020FC30(F32* a, F32* b, F32* out, float t);   // quaternion blend in a1=4,a2=3 out a3=4
void fn_8020F41C(F32* a, F32* b, F32* out);            // quaternion multiply in a1=4,a2=4 out a3=4
void fn_8020FA64(F32* q, F32* m);    // quaternion -> 4x4 matrix in a1=4 out a2=16
void fn_802AD814(char* o, F32* m);       // in a2=16
}

struct M4 { F32 m[16]; };

// o = a * b for affine 4x4 matrices (translation row 3).
#define MULA(o, a, b) do { \
    (o)[0] = (a)[0] * (b)[0] + (a)[1] * (b)[4] + (a)[2] * (b)[8]; \
    (o)[1] = (a)[0] * (b)[1] + (a)[1] * (b)[5] + (a)[2] * (b)[9]; \
    (o)[2] = (a)[0] * (b)[2] + (a)[1] * (b)[6] + (a)[2] * (b)[10]; \
    (o)[3] = lbl_80384348[0]; \
    (o)[4] = (a)[4] * (b)[0] + (a)[5] * (b)[4] + (a)[6] * (b)[8]; \
    (o)[5] = (a)[4] * (b)[1] + (a)[5] * (b)[5] + (a)[6] * (b)[9]; \
    (o)[6] = (a)[4] * (b)[2] + (a)[5] * (b)[6] + (a)[6] * (b)[10]; \
    (o)[7] = lbl_80384348[0]; \
    (o)[8] = (a)[8] * (b)[0] + (a)[9] * (b)[4] + (a)[10] * (b)[8]; \
    (o)[9] = (a)[8] * (b)[1] + (a)[9] * (b)[5] + (a)[10] * (b)[9]; \
    (o)[10] = (a)[8] * (b)[2] + (a)[9] * (b)[6] + (a)[10] * (b)[10]; \
    (o)[11] = lbl_80384348[0]; \
    (o)[12] = (a)[12] * (b)[0] + (a)[13] * (b)[4] + (a)[14] * (b)[8] + (b)[12]; \
    (o)[13] = (a)[12] * (b)[1] + (a)[13] * (b)[5] + (a)[14] * (b)[9] + (b)[13]; \
    (o)[14] = (a)[12] * (b)[2] + (a)[13] * (b)[6] + (a)[14] * (b)[10] + (b)[14]; \
    (o)[15] = lbl_80384344[0]; \
} while (0)

// Evaluate a bone's animation channels (bytes at +0xca..0xcf of the bone info at +0xd8) into a
// rotation, turn it into a matrix rotating about the pivot at info+0x94 and apply it.
extern "C" void fn_802ADD1C(char* o) {
    char* b = F(char*, o, 0xd8);
    float v[3];
    float q[4];
    float tmp[4];
    fn_8020F814(fn_802AD9C0(fn_802AD9D8(F(char*, o, 0xd0), F(unsigned char, b, 0xce))), v);
    if (F(unsigned char, b, 0xca)) {
        q[0] = (float)F(unsigned char, b, 0xcb) * (v[0] * 0.01f);
        q[1] = (float)F(unsigned char, b, 0xcc) * (v[1] * 0.01f);
        q[2] = (float)F(unsigned char, b, 0xcd) * (v[2] * 0.01f);
        q[3] = 1.0f;
    } else if (F(unsigned char, b, 0xcb)) {
        fn_8020F138(tmp);
        fn_8020FC30(tmp, v, q, (float)F(unsigned char, b, 0xcb) * 0.01f);
        if (F(unsigned char, b, 0xcc) && F(unsigned char, b, 0xcf)) {
            float p[4];
            float r2[4];
            p[0] = q[0]; p[1] = q[1]; p[2] = q[2]; p[3] = q[3];
            fn_8020F814(fn_802AD9C0(fn_802AD9D8(F(char*, o, 0xd0), F(unsigned char, b, 0xcf))), v);
            fn_8020F138(tmp);
            fn_8020FC30(tmp, v, r2, (float)F(unsigned char, b, 0xcc) * 0.01f);
            fn_8020F41C(p, r2, q);
        }
    } else if (F(unsigned char, b, 0xcd)) {
        fn_8020F138(q);
        q[0] = (float)F(unsigned char, b, 0xcd) * (v[0] * 0.01f);
    }
    M4 M;
    fn_8020FA64(q, M.m);
    F32* off = (F32*)(b + 0x94);
    M4 A;
    A.m[0] = M.m[0]; A.m[1] = M.m[1]; A.m[2] = M.m[2]; A.m[3] = lbl_80384348[0];
    A.m[4] = M.m[4]; A.m[5] = M.m[5]; A.m[6] = M.m[6]; A.m[7] = lbl_80384348[0];
    A.m[8] = M.m[8]; A.m[9] = M.m[9]; A.m[10] = M.m[10]; A.m[11] = lbl_80384348[0];
    A.m[12] = M.m[12] + off[0]; A.m[13] = M.m[13] + off[1]; A.m[14] = M.m[14] + off[2]; A.m[15] = lbl_80384344[0];
    fn_8000FBA0(M.m, A.m);
    M4 N;
    N.m[0] = lbl_80384344[0]; N.m[1] = lbl_80384348[0]; N.m[2] = lbl_80384348[0]; N.m[3] = lbl_80384348[0];
    N.m[4] = lbl_80384348[0]; N.m[5] = lbl_80384344[0]; N.m[6] = lbl_80384348[0]; N.m[7] = lbl_80384348[0];
    N.m[8] = lbl_80384348[0]; N.m[9] = lbl_80384348[0]; N.m[10] = lbl_80384344[0]; N.m[11] = lbl_80384348[0];
    N.m[12] = -off[0]; N.m[13] = -off[1]; N.m[14] = -off[2]; N.m[15] = lbl_80384344[0];
    M4 T;
    MULA(T.m, N.m, M.m);
    fn_8000FBA0(M.m, T.m);
    fn_802AD814(o, M.m);
}
