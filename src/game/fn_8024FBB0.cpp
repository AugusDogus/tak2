#include "port/types.h"
#include "math/vec.h"
struct M4 { F32 m[16]; };
struct Item { char pad[0x28]; Vec3f pos; };
struct Node {
    S32 f0;
    U32 flags;
    GP(char) frame;
    Vec3f local;      // 0x0c
    Vec3f pos;        // 0x18
    Vec3f vel;        // 0x24
    Vec3f prev;       // 0x30
    Vec3f old;        // 0x3c
    char pad[0x54 - 0x48];
    F32 f54, f58;
    char pad1[0x6c - 0x5c];
};
struct Sys {
    char pad[8];
    S32 count;
    GP(Item) items;
    GP(M4) inv;
    char pad1[0x3c - 0x14];
    GP(Node) nodes;
    char pad2[0xf4 - 0x40];
    S32 ff4;
};
extern "C" {
extern U32 lbl_80407058;
extern U32 lbl_80407054;
M4* fn_802AE24C(char*);
void fn_8024C648(Sys*, int, int);
void fn_8023F858(Sys*);
}
static inline Vec3f operator*(const Vec3f& v, const M4& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8] + M.m[12],
                 v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9] + M.m[13],
                 v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10] + M.m[14]);
}
static inline int Fixed(unsigned f)
{
    int r = 0;
    if (!(f & lbl_80407058) && (f & lbl_80407054)) r = 1;
    return r;
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Puts all particles at the given points (the fixed ones at their frames), solves once and clears the history.
extern "C" void fn_8024FBB0(Sys* o, Vec3f* pts, int arg)
{
    int i;
    for (i = 0; i < o->count; i++) {
        if (Fixed(o->nodes[i].flags)) {
            o->nodes[i].f58 = 0.0f;
            if (o->nodes[i].frame)
                o->items[i].pos = o->nodes[i].local * *fn_802AE24C(o->nodes[i].frame) * *o->inv;
            else
                o->items[i].pos = o->nodes[i].local;
        } else {
            o->nodes[i].f58 = o->nodes[i].f54;
            o->items[i].pos = pts[i];
        }
    }
    o->ff4 = 0;
    fn_8024C648(o, 0, arg);
    for (i = 0; i < o->count; i++) {
        o->nodes[i].pos = o->items[i].pos;
        o->nodes[i].old = o->nodes[i].pos;
        o->nodes[i].prev = o->nodes[i].old;
        Zero(o->nodes[i].vel);
    }
    fn_8023F858(o);
}
