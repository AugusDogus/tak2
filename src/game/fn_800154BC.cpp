#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_RET=fn_8006687C=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x9250003c=0,0x92600034=0,0x9260003c=0
// ppcdiff-run: PPC_RET=fn_8006687C=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x9250003c=0,0x92600034=0x3f800000,0x9260003c=0
// ppcdiff-run: PPC_RET=fn_8006687C=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x9250003c=0,0x92600034=0xbf800000,0x9260003c=0
// ppcdiff-run: PPC_RET=fn_8006687C=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x9250003c=0,0x92600034=0x3f800000,0x9260003c=0x7fc00000
// ppcdiff-run: PPC_RET=fn_8006687C=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x9250003c=0,0x92600034=0x3f800000,0x9260003c=0xc7000000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_8006687C=0
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern F32 lbl_80406F68, lbl_80406F6C;  // pi, 2pi
extern F32 lbl_803466E4[], lbl_803466E8[], lbl_803466EC[], lbl_803466F0[];  // 0, 0.5, 1000, -1000
int fn_802AB650(void*, void*);
void fn_802AB5A4(void*, void*, float);
float fn_8018C24C(float, float);        // atan2f
char* fn_8006687C(void*, Vec3f*, Vec3f*);  // target near point
}
static inline float Atan2(float y, float x, float z) {
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * lbl_803466E8[0];
        return -lbl_80406F68 * lbl_803466E8[0];
    }
    return fn_8018C24C(y, x);
}
static inline float Sane(float a) {
    if (a > lbl_803466EC[0] || !(a >= lbl_803466F0[0])) a = lbl_803466E4[0];
    return a;
}
static inline float WrapPi(float a) {
    float pi = lbl_80406F68;
    while (a < -pi) a += lbl_80406F6C;
    while (a > pi) a -= lbl_80406F6C;
    return a;
}

// Script (unused int): computes the heading to the target near the caller but returns 0
// (the computed angle is discarded, as in the original).
extern "C" void fn_800154BC(char* a, void* b) {
    fn_802AB650(a, b);
    char* self = F(char*, a, 0xc8);
    float r = lbl_803466E4[0];
    Vec3f p = F(Vec3f, self, 0x34);
    Vec3f* pp = &p;
    Vec3f out;
    char* t = fn_8006687C(lbl_80404F64, pp, &out);
    if (t) {
        *pp = F(Vec3f, t, 0x34);
        Vec3f d = *pp - F(Vec3f, self, 0x34);
        float ang = WrapPi(Sane(Atan2(d.x, d.z, r)));
    }
    fn_802AB5A4(a, b, r);
}
