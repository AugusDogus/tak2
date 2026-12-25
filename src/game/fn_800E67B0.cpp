#include "port/types.h"
#include "math/vec.h"
struct Obj { char p0[0x34]; Vec3f pos; Mtx33 rot; char p1[0x544 - 0x64]; Vec3f off; };
static inline Vec3f AddX(const Vec3f& a, float dx) { return Vec3f(a.x + dx, a.y, a.z); }
// World position of the point at +0x544 (object space).
extern "C" void fn_800E67B0(Obj* p, Vec3f* out) {
    Vec3f o(0.0f, 0.0f, 0.0f);
    *out = AddX(p->off, o.x) * p->rot + p->pos;
}
