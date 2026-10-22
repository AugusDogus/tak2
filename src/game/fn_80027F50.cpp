#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void*, void*);
char* fn_801D5FBC(void*, void*, int);
float fn_8018D424(float);               // sinf
float fn_8018D25C(float);               // cosf
extern float lbl_803472E8[], lbl_803472EC[];
}

static inline void Mul(Mtx33& M, const Mtx33& R) {
    Mtx33 T;
    T.m[0] = M.m[0] * R.m[0] + M.m[1] * R.m[3] + M.m[2] * R.m[6];
    T.m[1] = M.m[0] * R.m[1] + M.m[1] * R.m[4] + M.m[2] * R.m[7];
    T.m[2] = M.m[0] * R.m[2] + M.m[1] * R.m[5] + M.m[2] * R.m[8];
    T.m[3] = M.m[3] * R.m[0] + M.m[4] * R.m[3] + M.m[5] * R.m[6];
    T.m[4] = M.m[3] * R.m[1] + M.m[4] * R.m[4] + M.m[5] * R.m[7];
    T.m[5] = M.m[3] * R.m[2] + M.m[4] * R.m[5] + M.m[5] * R.m[8];
    T.m[6] = M.m[6] * R.m[0] + M.m[7] * R.m[3] + M.m[8] * R.m[6];
    T.m[7] = M.m[6] * R.m[1] + M.m[7] * R.m[4] + M.m[8] * R.m[7];
    T.m[8] = M.m[6] * R.m[2] + M.m[7] * R.m[5] + M.m[8] * R.m[8];
    M.m[0] = T.m[0];
    M.m[1] = T.m[1];
    M.m[2] = T.m[2];
    M.m[3] = T.m[3];
    M.m[4] = T.m[4];
    M.m[5] = T.m[5];
    M.m[6] = T.m[6];
    M.m[7] = T.m[7];
    M.m[8] = T.m[8];
}

// Script (object, rx, ry, rz): set the object's rotation (+0x854 angles, +0x40 matrix) to
// RotZ(rz) * RotX(rx) * RotY(ry).
extern "C" void fn_80027F50(char* a, void* b) {
    Mtx33 R;
    char* o = fn_801D5FBC(a, b, 0);
    Vec3f* ang = &F(Vec3f, o, 0x854);
    Mtx33& M = F(Mtx33, o, 0x40);
    ang->x = fn_802AB6B8(a, b);
    ang->y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    ang->z = z;
    float s = fn_8018D424(z);
    float c = fn_8018D25C(z);
    float zero = lbl_803472E8[0];
    float one = lbl_803472EC[0];
    M.m[0] = c; M.m[1] = s; M.m[3] = -s; M.m[4] = c;
    M.m[2] = zero; M.m[5] = zero; M.m[6] = zero; M.m[7] = zero; M.m[8] = one;
    s = fn_8018D424(ang->x);
    c = fn_8018D25C(ang->x);
    R.m[0] = one; R.m[4] = c; R.m[8] = c; R.m[7] = -s; R.m[1] = zero; R.m[5] = s;
    R.m[2] = zero; R.m[3] = zero; R.m[6] = zero;
    Mul(M, R);
    s = fn_8018D424(ang->y);
    c = fn_8018D25C(ang->y);
    R.m[0] = c; R.m[4] = one; R.m[7] = zero; R.m[1] = zero; R.m[2] = -s; R.m[8] = c;
    R.m[3] = zero; R.m[5] = zero; R.m[6] = s;
    Mul(M, R);
}
