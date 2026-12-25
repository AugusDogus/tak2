#include "port/types.h"
#include "math/vec.h"
struct Sys { char pad[0x178]; F32 scale; };
struct Box { char pad[0x10]; Vec3f ext; char pad1[4]; GP(Mtx33) rot; GP(Vec3f) pos; };
static inline Vec3f InvMul(const Vec3f& v, const Mtx33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline Vec3f operator+=(Vec3f& v, float k)
{
    Vec3f t(v.x + k, v.y + k, v.z + k);
    v = t;
    return t;
}
// Brings a point into the space of the box and returns the grown half extents of the box.
extern "C" void fn_8024E238(Sys* o, Box* b, Vec3f* p, Vec3f* pos, Vec3f* ext, float r)
{
    *pos = InvMul(*p - *b->pos, *b->rot);
    *ext = b->ext * o->scale;
    *ext += o->scale * r;
}
