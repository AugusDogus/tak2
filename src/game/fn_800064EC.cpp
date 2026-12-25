#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern int lbl_80390900[42];                 // skeleton node ids searched
char* ts_PopActor(void*, void*, int);
float ts_PopFloat(void*, void*);
char* fn_8023B9F8(void*, int);               // node by id
int Bone__IsRenderable(void*);                      // node usable
void Bone__SetHidden(void*, int);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
}

static inline const Vec3f& Pos(char* a) { return F(Vec3f, a, 0x34); }
static inline const Mtx33& Rot(char* a) { return F(Mtx33, a, 0x40); }

static inline void NodeLocal(Vec3f& p, char* node) {
    char* n = F(char*, node, 0xd8);
    p.Set(F(float, n, 0x30), F(float, n, 0x34), F(float, n, 0x38));
}

// Script: nearest UNUSABLE skeleton node of actor arg0 to point (arg1..arg3); result is whether
// it is unusable, node world position in the return registers; within range arg4 it is re-enabled.
// (Mirror of Planetarium__TowerFindGunkBonePosHide.)
// Note: node 0 seeds the search without the actor rotation (as in the original).
static inline void Inline1(void* a, void* b, Vec3f& p) { ts_PushFloat(a, b, p.x); ts_PushFloat(a, b, p.y); ts_PushFloat(a, b, p.z); }
extern "C" void Planetarium__TowerFindGunkBonePosShow(void* a, void* b) {
    int bestI = 0;
    char* actor = ts_PopActor(a, b, 0);
    Vec3f p;
    Vec3f q;
    Vec3f d;
    q.x = ts_PopFloat(a, b);
    q.y = ts_PopFloat(a, b);
    q.z = ts_PopFloat(a, b);
    float range = ts_PopFloat(a, b);

    NodeLocal(p, fn_8023B9F8(actor, lbl_80390900[0]));
    p += Pos(actor);
    d = q - p;
    float best = (d * d).Ref().Sum();
    char* node;
    for (int i = 1; i <= 41; i++) {
        node = fn_8023B9F8(actor, lbl_80390900[i]);
        NodeLocal(p, node);
        p = p * Rot(actor);
        p += Pos(actor);
        d = q - p;
        __typeof__((d * d).Ref().Sum()) t1 = (d * d).Ref().Sum(); if (t1 < best) {
            if (!Bone__IsRenderable(node)) {
                bestI = i;
                best = (d * d).Ref().Sum();
            }
        }
    }
    node = fn_8023B9F8(actor, lbl_80390900[bestI]);
    NodeLocal(p, node);
    p = p * Rot(actor);
    p += Pos(actor);
    int missing = Bone__IsRenderable(node) ^ 1;
    ts_PushInt(a, b, missing);
    if (missing && best < range) Bone__SetHidden(node, 1);
    Inline1(a, b, p);
}
