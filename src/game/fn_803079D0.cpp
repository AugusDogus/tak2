#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) PORT_F(T, p, off)
struct M44 { F32 m[16]; };                    // row-vector affine transform, translation in row 3
static inline Vec3f Xform(const Vec3f& v, const M44& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8] + M.m[12],
                 v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9] + M.m[13],
                 v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10] + M.m[14]);
}
static inline Vec3f Sub(const Vec3f& v, float r) { return Vec3f(v.x - r, v.y - r, v.z - r); }
static inline Vec3f Add(const Vec3f& v, float r) { return Vec3f(v.x + r, v.y + r, v.z + r); }
// World bounds of a node: matrix +0x10, sphere centre +0x50, radius +0x5c, box min +0x60, max +0x6c.
struct Bounds { char pad[0x10]; M44 xf; Vec3f c; F32 r; Vec3f lo; Vec3f hi; };

// Place the local bounding sphere (centre at +4 of s) in world space and derive its box.
extern "C" void RenderNode__UpdateSphereBounds(char* s, Bounds* b) {
    b->c = Xform(F(Vec3f, s, 4), b->xf);
    b->lo = Sub(b->c, b->r);
    b->hi = Add(b->c, b->r);
}
