#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Q {
    VS8(a)
    virtual Vec3f VelocityAt(const Vec3f& p); // fn_801B0D30 for rigid bodies
    VS2(b)
    virtual int V11(const Vec3f& p, const Vec3f& n, int i);
};
struct S { VS8(a) VS8(b) VS3(c) virtual void V19(const Vec3f& p, const Vec3f& vel, const Vec3f& n, int r); };
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
extern "C" void fn_801B30B4(S* self, Q* o, const Vec3f& p, const Vec3f& n)
{
    Vec3f vel = o->VelocityAt(p);
    int r = o->V11(p, Neg(n), -1);
    self->V19(p, vel, n, r);
}
