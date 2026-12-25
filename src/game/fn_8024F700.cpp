#include "port/types.h"
struct Vec { F32 x, y, z; };
extern "C" {
extern const U32 lbl_80407058;
extern const U32 lbl_80407054;
void fn_801BDB9C(Vec*, int, float);
void DebugDraw__Cylinder(Vec*, Vec*, int, float);
void fn_801BDA74(Vec*, Vec*, int);
void fn_801BDB48(Vec*, int, float);
}
struct Bone { S32 id; char pad4[0x24]; Vec pos; };
struct Node {
    S32 f0;
    U32 flags;
    char pad8[0x60];
    F32 radius;
};
struct Chain {
    char pad0[8];
    S32 count;
    GP(Bone) bones;
    char pad10[8];
    F32 scale;
    char pad1c[0x20];
    GP(Node) nodes;
    char pad40[0x138];
    F32 size;
    int Fixed(int i)
    {
        int r = 0;
        if (!(nodes[i].flags & lbl_80407058) && (nodes[i].flags & lbl_80407054)) r = 1;
        return r;
    }
};
// Debug drawing of a chain: capsules between the free nodes, spheres where only one end is free.
extern "C" void fn_8024F700(Chain* o, int color, int lines)
{
    if (!o->Fixed(0) && o->Fixed(1)) {
        fn_801BDB9C(&o->bones[0].pos, color % 7, o->size * o->scale * o->nodes[0].radius);
        color++;
    }
    for (int i = 1; i < o->count; i++) {
        int c = color % 7;
        int drawn = 0;
        if (o->Fixed(i - 1)) {
            if (!o->Fixed(i) && (i == o->count - 1 || o->Fixed(i + 1))) {
                fn_801BDB9C(&o->bones[i].pos, color % 7, o->size * o->scale * o->nodes[i].radius);
                drawn = 1;
            }
        } else if (!o->Fixed(i)) {
            DebugDraw__Cylinder(&o->bones[i - 1].pos, &o->bones[i].pos, c, o->scale * o->size * o->nodes[i].radius);
            float outer = o->size * 1.414f;
            DebugDraw__Cylinder(&o->bones[i - 1].pos, &o->bones[i].pos, c + 8, o->scale * outer * o->nodes[i].radius);
            drawn = 1;
        }
        if (lines) {
            fn_801BDA74(&o->bones[i - 1].pos, &o->bones[i].pos, c);
            fn_801BDB48(&o->bones[i - 1].pos, c, 0.05f);
            fn_801BDB48(&o->bones[i].pos, c, 0.05f);
            drawn = 1;
        }
        if (drawn) color++;
    }
}
