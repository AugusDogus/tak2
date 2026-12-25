#include "port/types.h"
#include "math/vec.h"
struct Mtx44 { F32 m[16]; };
struct Plane { Vec3f n; F32 d; };
struct Box { Vec3f lo, hi; };
struct Frustum {
    Plane local[8];
    Plane world[8];
    Vec3f corners[8];     // near and far rectangle
    Vec3f skyCorners[4];
    Box box;
    Box skyBox;
};
extern "C" {
extern Vec3f lbl_803D60DC[8];
void AABB__SetEmpty(Box*);
void fn_8026FB34(Box*, Vec3f*, int);
}
inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
// Point times an affine 4x4 matrix (translation in the last row).
inline Vec3f Transform(const Vec3f& v, const Mtx44& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8] + M.m[12],
                 v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9] + M.m[13],
                 v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10] + M.m[14]);
}
// Rotates a direction by the matrix, result in r and returned.
inline Vec3f Rotate(Vec3f& r, const Vec3f& v, const Mtx44& M)
{
    r.Set(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8],
          v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9],
          v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10]);
    return r;
}
// Moves the planes and the corners of the view volume to world space and rebuilds its bounds.
extern "C" void fn_80270A7C(Frustum* o, Mtx44* M)
{
    Vec3f p;
    for (int i = 0; i < 8; i++) {
        Rotate(o->world[i].n, o->local[i].n, *M);

        p = o->local[i].n * -o->local[i].d;
        p = Transform(p, *M);
        o->world[i].d = (-(o->world[i].n * p)).Sum();
    }
    for (int i = 0; i < 8; i++) lbl_803D60DC[i] = Transform(o->corners[i], *M);
    AABB__SetEmpty(&o->box);
    fn_8026FB34(&o->box, lbl_803D60DC, 8);
    for (int i = 0; i < 4; i++) lbl_803D60DC[4 + i] = Transform(o->skyCorners[i], *M);
    AABB__SetEmpty(&o->skyBox);
    fn_8026FB34(&o->skyBox, lbl_803D60DC, 8);
}
