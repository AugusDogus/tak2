#include "port/types.h"
#include "math/vec.h"
struct Obj { char pad[0x34]; Vec3f pos; char pad40[0x4dc - 0x40]; F32 speed; };
struct Target {
    GP(Obj) owner;
    S32 f4, f8, fc;
    Vec3f pos;
    Vec3f dest;
    Vec3f vel;
    F32 radius, radiusSq;
    S32 slots[2];
    char pad44[0x50 - 0x44];
    F32 f50, f54;
    char pad58[4];
    S32 f5c, f60, f64;
    char pad68[0x7c - 0x68];
    S32 f7c, f80, f84, f88, f8c;
    char pad90[0x9c - 0x90];
    S32 f9c, fa0;
};
extern "C" {
void Mover__CompactStateList(Target* t);
void fn_801FAA04(Target* t);
void* memset(void* p, int c, unsigned n);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Base initialiser: stores the placement (x, z, extents, flags, ids), links to the owner at +0 and snaps its position when it is already close.
extern "C" void fn_801F9F00(Target* t, float x, float z, float speed, int a, float v4, int b, int c, int d, float radius, int e, int f, int g, int h)
{
    t->f8 = 0;
    t->fc = 0;
    Zero(t->vel);
    t->dest.Set(x, 0.0f, z);
    Mover__CompactStateList(t);
    t->f80 = e;
    t->f84 = f;
    t->radius = radius;
    t->f8c = 0;
    t->radiusSq = radius * radius;
    fn_801FAA04(t);
    t->owner->speed = speed;
    t->f50 = t->owner->speed;
    t->f54 = v4;
    t->f5c = a;
    t->f60 = b;
    t->f64 = c;
    t->f7c = d;
    t->f8c = g;
    t->f9c = h;
    t->fa0 = 1;
    memset(t->slots, 0, sizeof(t->slots));
    t->f4 = 0;
    const Vec3f& p = t->pos;
    Vec3f& q = t->owner->pos;
    if (__builtin_fabsf(q.x - p.x) < 0.05f && __builtin_fabsf(q.z - p.z) < 0.05f) {
        q.x = p.x;
        t->owner->pos.z = p.z;
        t->f4 = 5;
    }
}
