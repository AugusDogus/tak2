#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
static inline V3 operator*(const V3& v, float k) { return V3(v.x * k, v.y * k, v.z * k); }
static inline V3 operator+(const V3& a, const V3& b) { return V3(a.x + b.x, a.y + b.y, a.z + b.z); }
struct W { char pad[0x10]; F32 f10; };
struct O {
    char pad[4]; GP(W) w; V3 p8; char pad2[0x14 - 0x14]; V3 p14; char pad3[0x50 - 0x20]; V3 p50; V3 p5c; V3 p68; V3 p74; char pad4[0xa4 - 0x80]; V3 pa4;
};
extern "C" {
extern F32 lbl_80405960;
extern F32 lbl_80405964;
extern V3 lbl_803E7434;
}
extern "C" void fn_802F46E0(O* o)
{
    o->p68 = o->p8;
    o->p74 = o->p14;
    o->p68 = o->p68 + o->p50 * lbl_80405960;
    o->p74 = o->p74 + o->pa4 * lbl_80405964;
    o->p68 = o->p68 + lbl_803E7434 * o->w->f10;
}
