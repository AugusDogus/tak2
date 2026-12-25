#include "port/types.h"
struct Vec {
    F32 x, y, z;
    void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
struct Bone { S32 id; char pad4[0x24]; Vec pos; };
struct Node {
    char pad0[0x18];
    Vec pos;
    Vec vel;
    Vec prev;
    Vec last;
    char pad48[0x24];
};
struct Chain {
    char pad0[8];
    S32 count;
    GP(Bone) bones;
    char pad10[0x2c];
    GP(Node) nodes;
    char pad40[0x2c];
    F32 time;
    S32 steps;
};
extern "C" {
int Bone__IsRenderable(int);
void fn_8023ED30(Chain*);
void BoneChain__ApplyRootTransform(Chain*);
}
// Puts all nodes back on the bones, at rest.
extern "C" void fn_80249E80(Chain* o)
{
    if (Bone__IsRenderable(o->bones[1].id)) {
        fn_8023ED30(o);
        o->nodes[0].pos = o->bones[0].pos;
        o->nodes[0].vel.Zero();
        for (int i = 1; i < o->count; i++) {
            o->nodes[i].pos = o->bones[i].pos;
            o->nodes[i].vel.Zero();
            o->nodes[i].last = o->nodes[i].pos;
            o->nodes[i].prev = o->nodes[i].last;
        }
        o->steps = 0;
        o->time = 0.0f;
        BoneChain__ApplyRootTransform(o);
    }
}
