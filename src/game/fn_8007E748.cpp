#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8007FFC0(char*);
// Column form: M * v.
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
// Seek: push toward a point just above and in front of the target (+0x374; offset (0, 1, 4) in
// its frame) with strength 50 and damp the velocity direction (-40), both through the
// orientation (+0x40) and body (+0x1f8) matrices into the force accumulator (+0x30c), then
// run the common update (owns its literals).
extern "C" void fn_8007E748(char* o)
{
    Vec3f off(0.0f, 1.0f, 4.0f);
    float push = 50.0f, damp = -40.0f;
    char* t = F(char*, o, 0x374);
    off = off * F(Mtx33, t, 0x40);
    Vec3f d = F(Vec3f, t, 0x34) + off;
    d = d - F(Vec3f, o, 0x34);
    d.Normalize();
    Vec3f a = d * push;
    a = MulCol(F(Mtx33, o, 0x40), a);
    F(Vec3f, o, 0x30c) += MulCol(F(Mtx33, o, 0x1f8), a);
    Vec3f e = F(Vec3f, o, 0x64);
    e.Normalize();
    Vec3f g = e * damp;
    g = MulCol(F(Mtx33, o, 0x40), g);
    F(Vec3f, o, 0x30c) += MulCol(F(Mtx33, o, 0x1f8), g);
    fn_8007FFC0(o);
}
