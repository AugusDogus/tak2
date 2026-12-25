#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern int lbl_80390900[42];                 // skeleton node ids searched
char* fn_801D5FBC(void*, void*, int);
float fn_802AB6B8(void*, void*);
char* fn_8023B9F8(void*, int);               // node by id
int fn_802AD408(void*);                      // node usable
void fn_802AD37C(void*, int);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
}

static inline const Vec3f& Pos(char* a) { return F(Vec3f, a, 0x34); }
static inline const Mtx33& Rot(char* a) { return F(Mtx33, a, 0x40); }

static inline void NodeLocal(Vec3f& p, char* node) {
    char* n = F(char*, node, 0xd8);
    p.Set(F(float, n, 0x30), F(float, n, 0x34), F(float, n, 0x38));
}

// Script: nearest UNUSABLE skeleton node of actor arg0 to point (arg1..arg3); result is whether
// it is unusable, node world position in the return registers; within range arg4 it is re-enabled.
// (Mirror of fn_80005FD4.)
// Note: node 0 seeds the search without the actor rotation (as in the original).
static inline void Inline1(void* a, void* b, Vec3f& p) { fn_802AB5A4(a, b, p.x); fn_802AB5A4(a, b, p.y); fn_802AB5A4(a, b, p.z); }
extern "C" void fn_800064EC(void* a, void* b) {
    int bestI = 0;
    char* actor = fn_801D5FBC(a, b, 0);
    Vec3f p;
    Vec3f q;
    Vec3f d;
    q.x = fn_802AB6B8(a, b);
    q.y = fn_802AB6B8(a, b);
    q.z = fn_802AB6B8(a, b);
    float range = fn_802AB6B8(a, b);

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
            if (!fn_802AD408(node)) {
                bestI = i;
                best = (d * d).Ref().Sum();
            }
        }
    }
    node = fn_8023B9F8(actor, lbl_80390900[bestI]);
    NodeLocal(p, node);
    p = p * Rot(actor);
    p += Pos(actor);
    int missing = fn_802AD408(node) ^ 1;
    fn_802AB564(a, b, missing);
    if (missing && best < range) fn_802AD37C(node, 1);
    Inline1(a, b, p);
}
