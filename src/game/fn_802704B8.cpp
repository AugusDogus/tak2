#include "port/types.h"
#include "math/vec.h"
struct Box { Vec3f lo, hi; };
// The pointer, or null when it is not wanted.
inline Vec3f* Wanted(Vec3f* p, bool on) { return on ? p : 0; }
extern "C" void fn_801BDA74(Vec3f*, Vec3f*, int);   // debug line
// Draws the twelve edges of the box.
extern "C" void fn_802704B8(Box* b)
{
    Vec3f c[8];
    Vec3f* hi = Wanted(&b->hi, true);
    c[0] = b->lo;
    c[1] = c[0];
    c[1].z = hi->z;
    c[2] = c[1];
    c[2].y = hi->y;
    c[3] = c[2];
    c[3].z = b->lo.z;
    c[4] = b->lo;
    c[4].x = hi->x;
    c[5] = c[4];
    c[5].z = hi->z;
    c[6] = c[5];
    c[6].y = hi->y;
    c[7] = c[6];
    c[7].z = b->lo.z;
    fn_801BDA74(&c[0], &c[1], 6);
    fn_801BDA74(&c[1], &c[2], 6);
    fn_801BDA74(&c[2], &c[3], 6);
    fn_801BDA74(&c[3], &c[0], 6);
    fn_801BDA74(&c[4], &c[5], 6);
    fn_801BDA74(&c[5], &c[6], 6);
    fn_801BDA74(&c[6], &c[7], 6);
    fn_801BDA74(&c[7], &c[4], 6);
    fn_801BDA74(&c[0], &c[4], 6);
    fn_801BDA74(&c[1], &c[5], 6);
    fn_801BDA74(&c[2], &c[6], 6);
    fn_801BDA74(&c[3], &c[7], 6);
}
