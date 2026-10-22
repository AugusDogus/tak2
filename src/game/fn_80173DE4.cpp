#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/cross.h"
extern "C" {
extern const float lbl_80365BA4[], lbl_80365BA8[], lbl_80365BAC[];
float fn_8018BDD4(float);     // acosf
}
static inline void Nrm(Vec3f& v) { v *= lbl_80365BA4[0] / fn_8018CF54((v * v).Ref().Sum()); }
static inline float Clamp(float v, float lo, float hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
#define G F(char*, p, 0)

// Build p's orientation from a forward vector a and an up hint b: yaw (+0x36c) from a, rows of the
// +0x40 matrix = a, (c x a), (a x b) normalised.
extern "C" void fn_80173DE4(char* p, Vec3f* a, Vec3f* b) {
    Nrm(*a);
    Nrm(*b);
    Vec3f v = *a;
    v.y = lbl_80365BA8[0];
    Nrm(v);
    Vec3f w(lbl_80365BA4[0], lbl_80365BA8[0], lbl_80365BA8[0]);
    float d = Clamp((v * w).Ref().Sum(), lbl_80365BAC[0], lbl_80365BA4[0]);
    F(float, G, 0x36c) = fn_8018BDD4(d);
    if (!(v.z < lbl_80365BA8[0])) F(float, G, 0x36c) = -F(float, G, 0x36c);
    Vec3f* m0 = &F(Vec3f, G, 0x40);
    m0->x = a->x; m0->y = a->y; m0->z = a->z;
    Vec3f c = Cross(*a, *b);
    Nrm(c);
    Vec3f e = Cross(c, *a);
    Nrm(e);
    F(Vec3f, G, 0x40 + 0xc) = e;
    F(Vec3f, G, 0x40 + 0x18) = c;
}
