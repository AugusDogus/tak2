#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x9250003c=0,0x92600034=0,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=0/0/1
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x9250003c=0,0x92600034=0x3f800000,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=0/0/1
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0x3f800000,0x9250003c=0,0x92600034=0xbf800000,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=0/0/1
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0xbf800000,0x9250003c=0,0x92600034=0,0x9260003c=0x3f800000 PPC_RETFSEQ=fn_802AB6B8=0/0/100
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0x42c80000,0x9250003c=0,0x92600034=0,0x9260003c=0xbf800000 PPC_RETFSEQ=fn_802AB6B8=0/0/1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=a1+0xc8=0x92500000,0x92500034=0x7fc00000,0x9250003c=0,0x92600034=0,0x9260003c=0xbf800000 PPC_RETFSEQ=fn_802AB6B8=0/0/1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern float lbl_80345B5C[], lbl_80345B60[], lbl_80345B64[], lbl_80345B68[], lbl_80345B6C[];
extern float lbl_80345B70[], lbl_80345B74[];
extern F32 lbl_803D5278[];          // frame time
extern float lbl_80406F68, lbl_80406F6C, lbl_80406F70, lbl_80406F88;   // pi, 2pi, pi/2, deg
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
float fn_8018C24C(float, float);
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_80205680(void*, float);
}
static inline float Atan2(float y, float x) {
    float z = lbl_80345B64[0];
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * lbl_80345B68[0];
        return -lbl_80406F68 * lbl_80345B68[0];
    }
    return fn_8018C24C(y, x);
}
static inline float Max(float a, float b) { float r = b; if (a > b) r = a; return r; }
static inline float Min(float a, float b) { float r = b; if (a < b) r = a; return r; }
static inline float WrapSane(float a) {
    if (a > lbl_80345B6C[0] || !(a >= lbl_80345B70[0])) a = lbl_80345B64[0];
    float pi = lbl_80406F68;
    while (a < -pi) a += lbl_80406F6C;
    while (a > pi) a -= lbl_80406F6C;
    return a;
}

// Script: orbit the caller around (arg1, arg2) at radius sqrt(arg3), moving round towards
// object arg0; returns whether it is still more than the tolerance angle away from it.
extern "C" void fn_8000D75C(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    Vec3f c;
    Vec3f* cp = &c;
    c.x = fn_802AB6B8(a, b);
    cp->y = lbl_80345B5C[0];
    cp->z = fn_802AB6B8(a, b);
    float R = fn_8018CF54(fn_802AB6B8(a, b));
    char* self = F(char*, a, 0xc8);
    Vec3f d = F(Vec3f, self, 0x34) - c;
    float r = fn_8018CF54(d.x * d.x + d.z * d.z);
    // ease the radius towards R
    if (r < R) r = Min(r + lbl_803D5278[0], R);
    else r = Max(r - lbl_803D5278[0], R);
    float step = lbl_803D5278[0] * lbl_80406F6C * (lbl_80345B60[0] / ((lbl_80406F68 + lbl_80406F68) * R));
    float target = Atan2(F(float, o, 0x34) - c.x, F(float, o, 0x3c) - cp->z);
    float ang = Atan2(F(float, self, 0x34) - c.x, F(float, self, 0x3c) - cp->z);
    float heading;
    if (WrapSane(ang - target) < lbl_80345B64[0]) {
        ang = WrapSane(ang - step);
        heading = ang - lbl_80406F70;
    } else {
        ang = WrapSane(ang + step);
        heading = ang + lbl_80406F70;
    }
    F(float, self, 0x34) = r * fn_8018D424(ang) + c.x;
    F(float, self, 0x3c) = r * fn_8018D25C(ang) + cp->z;
    fn_80205680(self, heading);
    int far = 0;
    if (!(__builtin_fabsf(WrapSane(ang - target)) <= lbl_80406F88 * lbl_80345B74[0])) far = 1;
    fn_802AB564(a, b, far);
}
