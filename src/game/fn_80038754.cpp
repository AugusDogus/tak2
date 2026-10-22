#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern S32 lbl_80405B68;                       // set once the rotation builder has run
float fn_8018D424(float);                      // sinf
float fn_8018D25C(float);                      // cosf
void fn_8020FA64(void*, void*);                // angles -> matrix
}

struct Mtx44 { F32 m[4][4]; };
extern "C" Mtx44 lbl_803BF0F8;                 // shared result matrix
extern "C" void fn_8000FBA0(Mtx44* dst, const Mtx44* src);   // matrix copy in a2=16f

// Elementary rotations (row vectors, translation row zero).
static inline void RotX(Mtx44& m, float a) {
    float s = fn_8018D424(a), c = fn_8018D25C(a);
    float z = 0.0f, one = 1.0f;
    m.m[0][0] = one; m.m[0][1] = z; m.m[0][2] = z; m.m[0][3] = z;
    m.m[1][0] = z; m.m[1][1] = c; m.m[1][2] = s; m.m[1][3] = z;
    m.m[2][0] = z; m.m[2][1] = -s; m.m[2][2] = c; m.m[2][3] = z;
    m.m[3][0] = z; m.m[3][1] = z; m.m[3][2] = z; m.m[3][3] = one;
}
static inline void RotY(Mtx44& m, float a) {
    float s = fn_8018D424(a), c = fn_8018D25C(a);
    float z = 0.0f, one = 1.0f;
    m.m[0][0] = c; m.m[0][1] = z; m.m[0][2] = -s; m.m[0][3] = z;
    m.m[1][0] = z; m.m[1][1] = one; m.m[1][2] = z; m.m[1][3] = z;
    m.m[2][0] = s; m.m[2][1] = z; m.m[2][2] = c; m.m[2][3] = z;
    m.m[3][0] = z; m.m[3][1] = z; m.m[3][2] = z; m.m[3][3] = one;
}
static inline void RotZ(Mtx44& m, float a) {
    float s = fn_8018D424(a), c = fn_8018D25C(a);
    float z = 0.0f, one = 1.0f;
    m.m[0][0] = c; m.m[0][1] = s; m.m[0][2] = z; m.m[0][3] = z;
    m.m[1][0] = -s; m.m[1][1] = c; m.m[1][2] = z; m.m[1][3] = z;
    m.m[2][0] = z; m.m[2][1] = z; m.m[2][2] = one; m.m[2][3] = z;
    m.m[3][0] = z; m.m[3][1] = z; m.m[3][2] = z; m.m[3][3] = one;
}

// t = a * Rot(angle) for the elementary rotations (the rotation's zero terms are folded away; the
// translation row is rotated like the others, column 3 is (0, 0, 0, 1)).
#define ROW(i, body) { float x = a.m[i][0], y = a.m[i][1], zz = a.m[i][2]; body; t.m[i][3] = 0.0f; }
static inline void MulX(Mtx44& t, const Mtx44& a, float s, float c) {
#define BODY(i) t.m[i][0] = x; t.m[i][1] = y * c + zz * -s; t.m[i][2] = y * s + zz * c
    ROW(0, BODY(0)) ROW(1, BODY(1)) ROW(2, BODY(2)) ROW(3, BODY(3)) t.m[3][3] = 1.0f;
#undef BODY
}
static inline void MulY(Mtx44& t, const Mtx44& a, float s, float c) {
#define BODY(i) t.m[i][0] = x * c + zz * s; t.m[i][1] = y; t.m[i][2] = x * -s + zz * c
    ROW(0, BODY(0)) ROW(1, BODY(1)) ROW(2, BODY(2)) ROW(3, BODY(3)) t.m[3][3] = 1.0f;
#undef BODY
}
static inline void MulZ(Mtx44& t, const Mtx44& a, float s, float c) {
#define BODY(i) t.m[i][0] = x * c + y * -s; t.m[i][1] = x * s + y * c; t.m[i][2] = zz
    ROW(0, BODY(0)) ROW(1, BODY(1)) ROW(2, BODY(2)) ROW(3, BODY(3)) t.m[3][3] = 1.0f;
#undef BODY
}

// Rotation matrix from the Euler angles at +0x74 (x), +0x78 (y), +0x7c (z); the composition
// order depends on the flags at +0x130 (0: x,y,z; 4: x,z,y; 0x4000000: z,x,y; 8: generic).
// Result lives in the shared matrix lbl_803BF0F8.
extern "C" Mtx44* fn_80038754(char* p) {
    F32* ang = &F(F32, p, 0x74);
    PORT_TEMP0(Mtx44, T);
    if (!lbl_80405B68) lbl_80405B68 = 1;
    float sn, cs;
    switch (F(U32, p, 0x130) & 0x400000c) {
    case 0:
        RotX(lbl_803BF0F8, ang[0]);
        sn = fn_8018D424(ang[1]); cs = fn_8018D25C(ang[1]);
        MulY(T, lbl_803BF0F8, sn, cs);
        fn_8000FBA0(&lbl_803BF0F8, &T);
        sn = fn_8018D424(ang[2]); cs = fn_8018D25C(ang[2]);
        MulZ(T, lbl_803BF0F8, sn, cs);
        fn_8000FBA0(&lbl_803BF0F8, &T);
        break;
    case 4:
        RotX(lbl_803BF0F8, ang[0]);
        sn = fn_8018D424(ang[2]); cs = fn_8018D25C(ang[2]);
        MulZ(T, lbl_803BF0F8, sn, cs);
        fn_8000FBA0(&lbl_803BF0F8, &T);
        sn = fn_8018D424(ang[1]); cs = fn_8018D25C(ang[1]);
        MulY(T, lbl_803BF0F8, sn, cs);
        fn_8000FBA0(&lbl_803BF0F8, &T);
        break;
    case 8:
        fn_8020FA64(ang, &lbl_803BF0F8);
        break;
    case 0x4000000:
        RotZ(lbl_803BF0F8, ang[2]);
        sn = fn_8018D424(ang[0]); cs = fn_8018D25C(ang[0]);
        MulX(T, lbl_803BF0F8, sn, cs);
        fn_8000FBA0(&lbl_803BF0F8, &T);
        sn = fn_8018D424(ang[1]); cs = fn_8018D25C(ang[1]);
        MulY(T, lbl_803BF0F8, sn, cs);
        fn_8000FBA0(&lbl_803BF0F8, &T);
        break;
    }
    return &lbl_803BF0F8;
}
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x0,0x80405B68=0x0,a1+0x74=0xbf874be3,a1+0x78=0xc00612ec,a1+0x7c=0x3f67d5da
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x0,0x80405B68=0x1,a1+0x74=0xc0242f39,a1+0x78=0x3e5c7583,a1+0x7c=0xbf4e4d44
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x4,0x80405B68=0x0,a1+0x74=0xc029ba79,a1+0x78=0x3d36bd97,a1+0x7c=0xc0319a07
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x4,0x80405B68=0x1,a1+0x74=0xbecbd728,a1+0x78=0xc0252cef,a1+0x7c=0xc01d2a8c
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x8,0x80405B68=0x0,a1+0x74=0xbee7e086,a1+0x78=0x3ffb05be,a1+0x7c=0xc01075c6
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x8,0x80405B68=0x1,a1+0x74=0xbfd48d6f,a1+0x78=0x3f43bcc8,a1+0x7c=0x402beb94
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x4000000,0x80405B68=0x0,a1+0x74=0x3eecdc3a,a1+0x78=0xbf1eb2e4,a1+0x7c=0x4036e1c8
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x4000000,0x80405B68=0x1,a1+0x74=0xc02e1cbc,a1+0x78=0x4009a6e2,a1+0x7c=0xbfa1947f
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0xc,0x80405B68=0x0,a1+0x74=0xc0089b26,a1+0x78=0xc012c48d,a1+0x7c=0xbf931601
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0xc,0x80405B68=0x1,a1+0x74=0x3ff2c8f9,a1+0x78=0xbff533bf,a1+0x7c=0x3efaacfb
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x4000004,0x80405B68=0x0,a1+0x74=0x3f555f00,a1+0x78=0xbf43ff54,a1+0x7c=0x3e92abc7
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x4000004,0x80405B68=0x1,a1+0x74=0xc027e398,a1+0x78=0xc0291cf7,a1+0x7c=0xbfe1d2df
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x400000c,0x80405B68=0x0,a1+0x74=0x3f8a8c14,a1+0x78=0xbede6fba,a1+0x7c=0xbf8ebc27
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0x400000c,0x80405B68=0x1,a1+0x74=0x3f036c4b,a1+0x78=0xbe8fd14e,a1+0x7c=0xbf99c769
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0xfffffff3,0x80405B68=0x0,a1+0x74=0x3fe2155c,a1+0x78=0x3f98d3e6,a1+0x7c=0xbfc488ac
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x130=0xfffffff3,0x80405B68=0x1,a1+0x74=0x3ee4a130,a1+0x78=0x3e1aceac,a1+0x7c=0x40100d84
