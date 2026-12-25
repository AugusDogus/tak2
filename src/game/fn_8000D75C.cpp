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
extern F32 lbl_803D5278[];          // frame time
extern F32 lbl_80406F68, lbl_80406F6C, lbl_80406F70, lbl_80406F88;   // pi, 2pi, pi/2, deg
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
float fn_8018C24C(float, float);
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_80205680(void*, float);
}
static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (!(y <= z)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
static inline float Norm(float a) {
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Deg(float d) { return lbl_80406F88 * d; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline float X(const Vec3f& v) { return v.x; }
static inline Vec3f& Pos(char* o) { return F(Vec3f, o, 0x34); }

// Script: orbit the caller around (arg1, arg2) at radius sqrt(arg3), moving round towards
// object arg0; returns whether it is still more than the tolerance angle away from it.
extern "C" void fn_8000D75C(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    Vec3f c;
    c.x = fn_802AB6B8(a, b);

    Vec3f& rc = c;
    rc.y = 3.39e38f;
    rc.z = fn_802AB6B8(a, b);
    float R = fn_8018CF54(fn_802AB6B8(a, b));
    char* self = F(char*, a, 0xc8);
    Vec3f d = Pos(self) - c;
    float r = fn_8018CF54(d.x * d.x + d.z * d.z);
    // ease the radius towards R
    if (!(r >= R)) {
        r += lbl_803D5278[0];
        r = Min(r, R);
    } else {
        r -= lbl_803D5278[0];
        r = Max(r, R);
    }
    float step = lbl_803D5278[0] * lbl_80406F6C * (3.2f / (lbl_80406F68 * 2.0f * R));
    float target = Atan2(Pos(o).x - c.x, Pos(o).z - Z(c));
    float ang = Atan2(Pos(self).x - c.x, Pos(self).z - Z(c));
    float heading;
    if (!(Norm(ang - target) >= 0.0f)) {
        ang = Norm(ang - step);
        heading = ang - lbl_80406F70;
    } else {
        ang = Norm(ang + step);
        heading = ang + lbl_80406F70;
    }
    Pos(self).x = X(c) + r * fn_8018D424(ang);
    Pos(self).z = Z(c) + r * fn_8018D25C(ang);
    fn_80205680(self, heading);
    int far = 0;
    if (!(__builtin_fabsf(Norm(ang - target)) <= Deg(150.0f))) far = 1;
    fn_802AB564(a, b, far);
}
