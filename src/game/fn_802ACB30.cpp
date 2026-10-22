#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern float lbl_803842C8[], lbl_803842CC[];   // 0.0f, 1.0f
F32* fn_8000FBA0(F32* d, const F32* s);   // 4x4 matrix copy out a1=16 in a2=16
void fn_8020FA64(char* src, F32* out);   // in a1=0 out a2=16
}

struct M4 { F32 m[16]; };

// o = a * b for affine 4x4 matrices (rows of 4 floats, last column 0,0,0,1; translation row 3).
#define MUL(o, a, b) do { \
    (o)[0] = (a)[0] * (b)[0] + (a)[1] * (b)[4] + (a)[2] * (b)[8]; \
    (o)[1] = (a)[0] * (b)[1] + (a)[1] * (b)[5] + (a)[2] * (b)[9]; \
    (o)[2] = (a)[0] * (b)[2] + (a)[1] * (b)[6] + (a)[2] * (b)[10]; \
    (o)[3] = lbl_803842C8[0]; \
    (o)[4] = (a)[4] * (b)[0] + (a)[5] * (b)[4] + (a)[6] * (b)[8]; \
    (o)[5] = (a)[4] * (b)[1] + (a)[5] * (b)[5] + (a)[6] * (b)[9]; \
    (o)[6] = (a)[4] * (b)[2] + (a)[5] * (b)[6] + (a)[6] * (b)[10]; \
    (o)[7] = lbl_803842C8[0]; \
    (o)[8] = (a)[8] * (b)[0] + (a)[9] * (b)[4] + (a)[10] * (b)[8]; \
    (o)[9] = (a)[8] * (b)[1] + (a)[9] * (b)[5] + (a)[10] * (b)[9]; \
    (o)[10] = (a)[8] * (b)[2] + (a)[9] * (b)[6] + (a)[10] * (b)[10]; \
    (o)[11] = lbl_803842C8[0]; \
    (o)[12] = (a)[12] * (b)[0] + (a)[13] * (b)[4] + (a)[14] * (b)[8] + (b)[12]; \
    (o)[13] = (a)[12] * (b)[1] + (a)[13] * (b)[5] + (a)[14] * (b)[9] + (b)[13]; \
    (o)[14] = (a)[12] * (b)[2] + (a)[13] * (b)[6] + (a)[14] * (b)[10] + (b)[14]; \
    (o)[15] = lbl_803842CC[0]; \
} while (0)

// Local-to-world matrix of a placed object: out = parent(+0xd8)->world * (scale(r5+0xc..) * rot(r5+0x18)
// with translation r5[0..2]) * object matrix at +0x80.
extern "C" void fn_802ACB30(char* o, F32* out, F32* r5) {
    M4 R;
    M4 B;
    M4 T;
    M4 T1;
    fn_8020FA64((char*)r5 + 0x18, R.m);
    T.m[0] = r5[3]; T.m[1] = lbl_803842C8[0]; T.m[2] = lbl_803842C8[0]; T.m[3] = lbl_803842C8[0];
    T.m[4] = lbl_803842C8[0]; T.m[5] = r5[4]; T.m[6] = lbl_803842C8[0]; T.m[7] = lbl_803842C8[0];
    T.m[8] = lbl_803842C8[0]; T.m[9] = lbl_803842C8[0]; T.m[10] = r5[5]; T.m[11] = lbl_803842C8[0];
    T.m[12] = lbl_803842C8[0]; T.m[13] = lbl_803842C8[0]; T.m[14] = lbl_803842C8[0]; T.m[15] = lbl_803842CC[0];
    MUL(T1.m, T.m, R.m);
    fn_8000FBA0(R.m, T1.m);
    R.m[12] = r5[0]; R.m[13] = r5[1]; R.m[14] = r5[2];
    MUL(T.m, R.m, (F32*)(o + 0x80));
    fn_8000FBA0(B.m, T.m);
    MUL(T.m, (F32*)(F(char*, o, 0xd8) + 0x40), B.m);
    fn_8000FBA0(out, T.m);
}
