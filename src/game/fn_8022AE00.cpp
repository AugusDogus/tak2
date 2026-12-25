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
static inline float X(const Vec3f& v) { return v.x; }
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
static inline int Has(U32 v, U32 f) { int r = 1; if (!(v & f)) r = 0; return r; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetX(Vec3f& v, float k) { v.x = k; }
static inline void SetY(Vec3f& v, float k) { v.y = k; }
static inline void SetZ(Vec3f& v, float k) { v.z = k; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Contact normal from the faces the contact points lie on, in world space; centre difference without points.
extern "C" void fn_8022AE00(BoxPair* p)
{
    if (p->count > 0) {
        Vec3f n[2];
        Zero(n[0]);
        Zero(n[1]);
        Vec3f unused;
        Zero(unused);
        for (int i = 0; i < p->count; i++) {
            unsigned k = p->keys[i];
            int side = Has(k, 8);
            if ((k & 1) == 0) {
                switch ((k >> 1) & 3) {
                case 0: SetX(n[side], X(n[side]) - 1.0f); break;
                case 1: SetY(n[side], Y(n[side]) - 1.0f); break;
                case 2: SetZ(n[side], Z(n[side]) - 1.0f); break;
                }
            } else {
                switch ((k >> 1) & 3) {
                case 0: SetX(n[side], X(n[side]) + 1.0f); break;
                case 1: SetY(n[side], Y(n[side]) + 1.0f); break;
                case 2: SetZ(n[side], Z(n[side]) + 1.0f); break;
                }
            }
        }
        p->normal = n[1] * *p->b->rot - n[0] * *p->a->rot;
    } else {
        p->normal = *p->a->pos - *p->b->pos;
    }
    p->flags |= 0x20;
}
