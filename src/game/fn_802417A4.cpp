#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern F32 lbl_80380880[], lbl_80380884[]; }   // 0.0f, 1.0f
#define VEC_ONE lbl_80380884[0]
#include "math/vec.h"
extern "C" {
F32* fn_8000FBA0(F32* d, const F32* s);   // 4x4 matrix copy out a1=16 in a2=16
F32* fn_802AE24C(char*);                      // node world matrix
}

struct M4 { F32 m[16]; };

// o = a * b for affine 4x4 matrices (rows of 4 floats, last column 0,0,0,1; translation row 3).
#define MUL(o, a, b) do { \
    (o)[0] = (a)[0] * (b)[0] + (a)[1] * (b)[4] + (a)[2] * (b)[8]; \
    (o)[1] = (a)[0] * (b)[1] + (a)[1] * (b)[5] + (a)[2] * (b)[9]; \
    (o)[2] = (a)[0] * (b)[2] + (a)[1] * (b)[6] + (a)[2] * (b)[10]; \
    (o)[3] = lbl_80380880[0]; \
    (o)[4] = (a)[4] * (b)[0] + (a)[5] * (b)[4] + (a)[6] * (b)[8]; \
    (o)[5] = (a)[4] * (b)[1] + (a)[5] * (b)[5] + (a)[6] * (b)[9]; \
    (o)[6] = (a)[4] * (b)[2] + (a)[5] * (b)[6] + (a)[6] * (b)[10]; \
    (o)[7] = lbl_80380880[0]; \
    (o)[8] = (a)[8] * (b)[0] + (a)[9] * (b)[4] + (a)[10] * (b)[8]; \
    (o)[9] = (a)[8] * (b)[1] + (a)[9] * (b)[5] + (a)[10] * (b)[9]; \
    (o)[10] = (a)[8] * (b)[2] + (a)[9] * (b)[6] + (a)[10] * (b)[10]; \
    (o)[11] = lbl_80380880[0]; \
    (o)[12] = (a)[12] * (b)[0] + (a)[13] * (b)[4] + (a)[14] * (b)[8] + (b)[12]; \
    (o)[13] = (a)[12] * (b)[1] + (a)[13] * (b)[5] + (a)[14] * (b)[9] + (b)[13]; \
    (o)[14] = (a)[12] * (b)[2] + (a)[13] * (b)[6] + (a)[14] * (b)[10] + (b)[14]; \
    (o)[15] = lbl_80380884[0]; \
} while (0)

// Facing direction of entry idx of the list t (count t+8, 0x34-byte records at t+0xc): the third row of
// node-local * node-world * t's matrix (t+0x10), normalised; (0,0,1) when idx is out of range or the row is null.
extern "C" void fn_802417A4(char* t, int idx, Vec3f* out) {
    if (idx >= 0 && idx < F(int, t, 8)) {
        char* node = F(char*, F(char*, t, 0xc) + idx * 0x34, 0);
        F32* local = F(F32*, node, 0xd8);
        F32* world = fn_802AE24C(node);
        M4 T;
        M4 T2;
        M4 R;
        M4 C;
        M4 C2;
        MUL(T.m, local, world);
        T2 = T;
        MUL(R.m, T2.m, F(F32*, t, 0x10));
        fn_8000FBA0(C.m, R.m);
        C2 = C;
        *out = Vec3f(C2.m[8], C2.m[9], C2.m[10]);
        float l = out->Length();
        if (!IsZero(l, VEC_ONE)) {
            *out *= VEC_ONE / l;
            return;
        }
    }
    out->y = lbl_80380880[0];
    out->z = lbl_80380884[0];
    out->x = lbl_80380880[0];
}
