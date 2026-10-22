#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_80363498[];
#define VEC_ONE lbl_80363498[0]
#include "math/vec.h"
extern "C" {
extern S32 lbl_80405BBC;
extern S32 lbl_80405BEC;
extern F32 lbl_803D5278[];
extern F32 lbl_8036349C[];
extern F32 lbl_803634A0[];
extern F32 lbl_803634A4[];
extern F32 lbl_803634A8[];
extern F32 lbl_803634AC[];
extern F32 lbl_803634B0[];
extern F32 lbl_80406F68;
extern F32 lbl_80406F6C;
extern char lbl_80363488[];
int fn_801B77D8(const char*, ...);
float fn_8018C24C(float, float);
void fn_801187FC(char*, int, int, int, int, int);
}

static inline float Ang(float x, float z) {
    float zero = lbl_8036349C[0];
    if (z == zero) {
        if (x == zero) return zero;
        if (x > zero) return lbl_80406F68 * lbl_803634A8[0];
        return -lbl_80406F68 * lbl_803634A8[0];
    }
    return fn_8018C24C(x, z);
}

static inline float Wrap(float a) {
    if (a > lbl_803634AC[0] || a < lbl_803634B0[0]) a = lbl_8036349C[0];
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}

// Move an object (+0) toward its target's position (+0x11c object, +0x24c): ease the target's
// speed (+0x258) toward 2, step the velocity (+0x64) and either snap onto the target (when the step
// would overshoot) and fire fn_801187FC, or advance and turn the heading (+0x36c) toward travel.
extern "C" void fn_80149434(char* p, int arg) {
    char* q = F(char*, p, 0);
    float dt = lbl_803D5278[0];
    F(int, q, 0x14) = lbl_80405BBC;
    char* tg = F(char*, p, 0x11c);
    Vec3f d = F(Vec3f, tg, 0x24c) - F(Vec3f, F(char*, p, 0), 0x34);
    Vec3f dn = d;
    dn.Normalize();
    float sp = F(float, F(char*, p, 0x11c), 0x258);
    Vec3f e2 = dn * sp * dt;
    if (e2.y < lbl_8036349C[0]) fn_801B77D8(lbl_80363488, e2.y);
    char* t2 = F(char*, p, 0x11c);
    float s = F(float, t2, 0x258);
    float k = dt * lbl_803634A0[0];
    float c = lbl_803634A4[0];
    if (s > c) {
        s = s - k;
        F(float, t2, 0x258) = s;
        if (s < c) F(float, t2, 0x258) = c;
    } else if (s < c) {
        s = s + k;
        F(float, t2, 0x258) = s;
        if (s > c) F(float, t2, 0x258) = c;
    }
    F(Vec3f, F(char*, p, 0), 0x64) = e2;
    char* r6 = F(char*, p, 0);
    Vec3f v = F(Vec3f, r6, 0x64);
    if ((v * v).Ref().Sum() > (d * d).Ref().Sum()) {
        F(Vec3f, r6, 0x34) = F(Vec3f, F(char*, p, 0x11c), 0x24c);
        F(int, F(char*, p, 0), 0x14) = lbl_80405BEC;
        F(int, p, 0xf8) = 0;
        float z = lbl_8036349C[0];
        Vec3f* vel = &F(Vec3f, F(char*, p, 0), 0x64);
        vel->x = z; vel->z = z; vel->y = z;
        Vec3f* a = &F(Vec3f, F(char*, p, 0), 0x3a4);
        a->x = z; a->z = z; a->y = z;
        fn_801187FC(F(char*, p, 0), 0x100, 1, 1, arg, 1);
    } else {
        Vec3f np = F(Vec3f, r6, 0x34) + F(Vec3f, r6, 0x64);
        F(Vec3f, r6, 0x34) = np;
        float ang = Ang(dn.x, dn.z) + lbl_80406F68;
        char* r10 = F(char*, p, 0);
        float heading = F(float, r10, 0x36c);
        float w1 = Wrap(ang);
        float w2 = Wrap(heading);
        float delta = Wrap(ang - heading);
        float lim = lbl_80406F68 * dt;
        float a = __builtin_fabs(delta);
        float m = lim;
        if (lim > a) m = a;
        if (!(delta >= lbl_8036349C[0])) m = -m;
        F(float, r10, 0x36c) = heading + m;
    }
}
