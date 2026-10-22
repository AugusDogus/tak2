#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_8007F7A8(char*);
// Column form: M * v.
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
// Homing: drop a lost target; otherwise push toward the target (flat direction x10) and brake the
// flat velocity direction (x -5), both through the orientation (+0x40) and body (+0x1f8) matrices
// into the force accumulator (+0x30c) (owns its literals).
extern "C" void fn_8007DF3C(char* o)
{
    if (!F(char*, o, 0x3dc)) return;
    if (!fn_8007F7A8(o)) {
        F(char*, o, 0x3dc) = 0;
        return;
    }
    Vec3f d = F(Vec3f, F(char*, o, 0x3dc), 0x34) - F(Vec3f, o, 0x34);
    Vec3f* pd = &d;
    pd->y = 0.0f;
    d.Normalize();
    Vec3f a = d * 10.0f;
    a = MulCol(F(Mtx33, o, 0x40), a);
    F(Vec3f, o, 0x30c) += MulCol(F(Mtx33, o, 0x1f8), a);
    Vec3f e = F(Vec3f, o, 0x64);
    e *= 1.0f / e.Length();
    Vec3f g = e * -5.0f;
    Vec3f* pg = &g;
    pg->y = 0.0f;
    g = MulCol(F(Mtx33, o, 0x40), g);
    F(Vec3f, o, 0x30c) += MulCol(F(Mtx33, o, 0x1f8), g);
}
