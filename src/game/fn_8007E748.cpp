#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Column form: M * v.
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
struct Body {
    char pad0[0x34]; Vec3f pos; Mtx33 rot; Vec3f vel; char pad70[0x1f8 - 0x70];
    Mtx33 inv; char pad21c[0x30c - 0x21c]; Vec3f force; char pad318[0x374 - 0x318]; GP(Body) target;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    void AddForce(const Vec3f& f) { force += MulCol(inv, f); }
};
extern "C" void fn_8007FFC0(Body*);
// Seek: push toward a point just above and in front of the target (+0x374; offset (0, 1, 4) in
// its frame) with strength 50 and damp the velocity direction (-40), both through the
// orientation (+0x40) and body (+0x1f8) matrices into the force accumulator (+0x30c), then
// run the common update.
extern "C" void fn_8007E748(Body* o)
{
    float push = 50.0f, damp = -40.0f;
    Vec3f off(0.0f, 0.0f, 4.0f);
    Vec3f& r = off;
    r.y = 1.0f;
    off = off * o->target->Rot();
    Vec3f d = o->target->Pos() + off;
    d = d - o->Pos();
    d.Normalize();
    Vec3f a = d * push;
    a = MulCol(o->Rot(), a);
    o->AddForce(a);
    Vec3f e = o->vel;
    e.Normalize();
    Vec3f g = e * damp;
    g = MulCol(o->Rot(), g);
    o->AddForce(g);
    fn_8007FFC0(o);
}
