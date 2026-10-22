#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_801BDA74(void*, void*, void*);   // debug line

// Debug box from min/max corners, optionally rotated by M (row-vector form) and offset by off.
extern "C" void fn_801BDBF0(const Vec3f* mn, const Vec3f* mx, const Mtx33* M, const Vec3f* off, void* col)
{
    Vec3f c[8];
    Vec3f* cp = c;
    c[0].x = mn->x; cp->y = mn->y; cp->z = mn->z;
    c[1].x = mx->x; c[1].y = mn->y; c[1].z = mn->z;
    c[2].x = mn->x; c[2].y = mx->y; c[2].z = mn->z;
    c[3].x = mx->x; c[3].y = mx->y; c[3].z = mn->z;
    c[4].x = mn->x; c[4].y = mn->y; c[4].z = mx->z;
    c[5].x = mx->x; c[5].y = mn->y; c[5].z = mx->z;
    c[6].x = mn->x; c[6].y = mx->y; c[6].z = mx->z;
    c[7].x = mx->x; c[7].y = mx->y; c[7].z = mx->z;
    if (M) for (int i = 0; i < 8; i++) cp[i] = cp[i] * *M;
    if (off) { Vec3f* p = cp; for (int i = 0; i < 8; i++, p++) *p += *off; }
    fn_801BDA74(&c[0], &c[1], col);
    fn_801BDA74(&c[1], &c[3], col);
    fn_801BDA74(&c[3], &c[2], col);
    fn_801BDA74(&c[2], &c[0], col);
    fn_801BDA74(&c[4], &c[5], col);
    fn_801BDA74(&c[5], &c[7], col);
    fn_801BDA74(&c[7], &c[6], col);
    fn_801BDA74(&c[6], &c[4], col);
    fn_801BDA74(&c[0], &c[4], col);
    fn_801BDA74(&c[1], &c[5], col);
    fn_801BDA74(&c[2], &c[6], col);
    fn_801BDA74(&c[3], &c[7], col);
}
