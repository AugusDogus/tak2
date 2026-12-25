#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
}
struct Sphere { Vec3f c; char pad[4]; F32 r; char pad2[8]; S32 kind; };

// Script (sphere): 0 if the caller is outside the sphere, else 0x2d for a kind-0x2d sphere or 1.
// (The comma expression reproduces the original temp order; probably a distance macro.)
extern "C" void HitCheckAttackEnemyRadius(char* a, void* b) {
    Sphere* s = (Sphere*)ts_PopInt(a, b);
    Vec3f d;
    if (!((d = F(Vec3f, F(char*, a, 0xc8), 0x34) - s->c, d * d).Ref().Sum() <= s->r * s->r)) {
        ts_PushInt(a, b, 0);
    } else if (s->kind == 0x2d) {
        ts_PushInt(a, b, 0x2d);
    } else {
        ts_PushInt(a, b, 1);
    }
}
