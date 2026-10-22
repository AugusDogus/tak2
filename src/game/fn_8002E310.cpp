#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);

extern const float lbl_80347504[], lbl_80347508[], lbl_8034750C[], lbl_80347510[];
void fn_800939A8(char*, int);
GP(void)* fn_800939CC(char*, int);
char* fn_80080810(void*, Mtx33*, Vec3f*, Vec3f*, Vec3f*, char*, void*, int, int);  // 7th arg not set by the caller (ppcdiff: skip a7)
}

// Script (object, x, y, z): spawn the object's effect 0x66 at (x, y, z) with identity
// orientation and an upward (0, k, 0) vector.
extern "C" void fn_8002E310(char* a, void* b) {
    Vec3f pos;
    Mtx33 M;
    Vec3f v0;
    Vec3f up;
    Vec3f* pu = &up;
    char* o = fn_801D5FBC(a, b, 0);
    int zi = 0;
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    float one = lbl_80347504[0];
    float zero = lbl_80347508[0];
    M.m[0] = one; M.m[1] = zero; M.m[2] = zero;
    M.m[3] = zero; M.m[4] = one; M.m[5] = zero;
    M.m[6] = zero; M.m[7] = zero; M.m[8] = one;
    v0.x = zero; v0.y = zero; v0.z = zero;
    up.x = zero; pu->y = lbl_8034750C[0]; pu->z = zero;
    fn_800939A8(o, 0x66);
    GP(void)* fx = fn_800939CC(o, 0x66);
    pos.Set(x, y, z);
    char* s = fn_80080810(*fx, &M, &pos, pu, &v0, o, 0, 0, zi);
    if (s) {
        F(int, s, 0x3dc) = zi;
        float k = lbl_80347510[0];
        F(float, s, 0x19c) = k;
        F(float, s, 0x1a0) = one / k;
    }
}
