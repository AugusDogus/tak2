#include "port/types.h"
#include "math/vec.h"
struct Item { char pad[0x28]; Vec3f pos; };
struct Node { char pad[0x68]; F32 size; };
struct Sys {
    char pad[0xc];
    GP(Item) items;
    char pad1[0x18 - 0x10];
    F32 radius;
    char pad2[0x3c - 0x1c];
    GP(Node) nodes;
    char pad3[0x178 - 0x40];
    F32 scale;
};
struct Box { char pad[0x10]; Vec3f ext; char pad1[4]; GP(Mtx33) rot; GP(Vec3f) pos; };
extern "C" Vec3f lbl_803D575C;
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
// out a4=3 a5=3 a6=3 a7=3
// Brings a particle into the space of the box: position, centre and half size of the swept segment, and the grown half extents of the box.
extern "C" void fn_8024E380(Sys* o, Box* b, int idx, Vec3f* pos, Vec3f* mid, Vec3f* half, Vec3f* ext)
{
    *pos = InvMul(o->items[idx].pos - *b->pos, *b->rot);
    *mid = (lbl_803D575C + *pos) * 0.5f;
    *half = *pos - *mid;
    *ext = b->ext * o->scale;
    *ext += o->scale * o->radius * o->nodes[idx].size;
}
