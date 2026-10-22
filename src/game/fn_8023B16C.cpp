#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F88;               // degrees -> radians
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
}

// out = a * b (row-major 3x3).
#define E(i, j) (a[(i) * 3] * b[j] + a[(i) * 3 + 1] * b[3 + (j)] + a[(i) * 3 + 2] * b[6 + (j)])
static inline void Mul(F32* o, const F32* a, const F32* b) {
    float t0 = E(0, 0), t1 = E(0, 1), t2 = E(0, 2), t3 = E(1, 0), t4 = E(1, 1), t5 = E(1, 2),
          t6 = E(2, 0), t7 = E(2, 1), t8 = E(2, 2);
    o[0] = t0; o[1] = t1; o[2] = t2; o[3] = t3; o[4] = t4; o[5] = t5; o[6] = t6; o[7] = t7; o[8] = t8;
}

struct Obj {
    char pad[0x30];
    VS8(a) VS8(b) VS1(c) virtual void U1();
    VS2(d) virtual void U2();
};

// Object: pos at +0x34, orientation matrix at +0x40 (Z, then X, then Y rotation from the Euler
// angles in degrees at e), velocities at +0x64/+0x70 cleared, then two vtable updates (+0x30).
extern "C" void fn_8023B16C(char* o, Vec3f* pos, Vec3f* e) {
    F(Vec3f, o, 0x34) = *pos;
    F32* M = (F32*)(o + 0x40);
    float a = e->z * lbl_80406F88;
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    M[0] = c; M[1] = s; M[2] = 0.0f;
    M[3] = -s; M[4] = c; M[5] = 0.0f;
    M[6] = 0.0f; M[7] = 0.0f; M[8] = 1.0f;
    float T[9];
    a = -e->x * lbl_80406F88;
    s = fn_8018D424(a);
    c = fn_8018D25C(a);
    T[0] = 1.0f; T[1] = 0.0f; T[2] = 0.0f;
    T[3] = 0.0f; T[4] = c; T[5] = s;
    T[6] = 0.0f; T[7] = -s; T[8] = c;
    Mul(M, M, T);
    a = e->y * lbl_80406F88;
    s = fn_8018D424(a);
    c = fn_8018D25C(a);
    T[0] = c; T[1] = 0.0f; T[2] = -s;
    T[3] = 0.0f; T[4] = 1.0f; T[5] = 0.0f;
    T[6] = s; T[7] = 0.0f; T[8] = c;
    Mul(M, M, T);
    F(float, o, 0x64) = 0.0f; F(float, o, 0x68) = 0.0f; F(float, o, 0x6c) = 0.0f;
    F(float, o, 0x70) = 0.0f; F(float, o, 0x74) = 0.0f; F(float, o, 0x78) = 0.0f;
    ((Obj*)o)->U1();
    ((Obj*)o)->U2();
}
