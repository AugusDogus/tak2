#include "math/vec.h"
extern "C" const F32 lbl_80406F90;
static inline Vec3f operator+(const Vec3f& a, float k) { return Vec3f(a.x + k, a.y + k, a.z + k); }
static inline Vec3f operator-(const Vec3f& a, float k) { return Vec3f(a.x - k, a.y - k, a.z - k); }
struct Box {
    Vec3f lo, hi;
    void Around(const Vec3f& c, float h) { lo = c - h; hi = c + h; }
};
struct Bounds { S32 kind; char pad4[0x28]; Box box; };
struct Sphere { char pad0[0x60]; Vec3f center; F32 radius; };
// Axis-aligned box around a sphere shape (kind 2). Returns 1.
extern "C" int fn_80181CFC(Sphere* p, Bounds* o)
{
    o->kind = 2;
    o->box.Around(p->center, p->radius * lbl_80406F90);
    return 1;
}
