#include "port/types.h"
#include "math/vec.h"
// Oriented box pair (kind 3): depths, relative frame, contact keys and points.
struct Bounds {
    Vec3f pos, half;
    const Vec3f& Half() const { return half; }
};
struct Obb {
    S32 type;
    Bounds box;
    F32 radius;
    GP(Mtx33) rot;
    GP(Vec3f) pos;
};
struct M44 { F32 m[4][4]; };
struct BoxPair {
    S32 p0[6];
    GP(Obb) a;
    GP(Obb) b;
    U32 flags;
    S32 near, hit;
    F32 depth[15];
    Vec3f axis;
    M44 rel;            // axes of b in the frame of a
    S32 count;
    S32 keys[48];       // face (axis * 2 + side) | box tag
    Vec3f pts[48];
    Vec3f normal;
};
struct Frame {
    F32 m[16];
    Vec3f Right() const { return Vec3f(m[0], m[1], m[2]); }
    Vec3f Up() const { return Vec3f(m[4], m[5], m[6]); }
    Vec3f Fwd() const { return Vec3f(m[8], m[9], m[10]); }
    Vec3f Pos() const { return Vec3f(m[12], m[13], m[14]); }
};
extern "C" void fn_8022A744(BoxPair* p, const Vec3f& c, const Vec3f& h, Obb* b, int tag);
// Clips the twelve edges of a box (frame m, half lengths h) against the box b.
extern "C" void fn_8022A118(BoxPair* p, const Frame* m, const Vec3f* h, Obb* b, int tag)
{
    Vec3f x, y, z;
    x = m->Right();
    y = m->Up();
    z = m->Fwd();
    x *= h->x;
    y *= h->y;
    z *= h->z;
    Vec3f c;
    c = m->Pos();
    Vec3f t = c + y;
    fn_8022A744(p, t + z, x, b, tag);
    fn_8022A744(p, t - z, x, b, tag);
    t = c - y;
    fn_8022A744(p, t + z, x, b, tag);
    fn_8022A744(p, t - z, x, b, tag);
    t = c + x;
    fn_8022A744(p, t + z, y, b, tag);
    fn_8022A744(p, t - z, y, b, tag);
    fn_8022A744(p, t + y, z, b, tag);
    fn_8022A744(p, t - y, z, b, tag);
    t = c - x;
    fn_8022A744(p, t + z, y, b, tag);
    fn_8022A744(p, t - z, y, b, tag);
    fn_8022A744(p, t + y, z, b, tag);
    fn_8022A744(p, t - y, z, b, tag);
}
