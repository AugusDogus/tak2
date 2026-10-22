#include "port/types.h"
struct V3 { F32 x, y, z; };
struct Box { V3 lo; V3 hi; };
extern "C" void fn_801BDA74(V3*, V3*, int);
extern "C" void fn_802704B8(Box* b)
{
    V3 c[8];
    c[0] = b->lo;
    c[1] = c[0];
    c[1].z = b->hi.z;
    c[2] = c[1];
    c[2].y = b->hi.y;
    c[3] = c[2];
    c[3].z = b->lo.z;
    c[4] = b->lo;
    c[4].x = b->hi.x;
    c[5] = c[4];
    c[5].z = b->hi.z;
    c[6] = c[5];
    c[6].y = b->hi.y;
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
