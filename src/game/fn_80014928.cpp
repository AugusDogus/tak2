#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern const F32 lbl_803466AC[];            // 0.0f
extern const F32 lbl_803466B0[];            // 0.5f
char* ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
}
struct Sphere { Vec3f c; char pad[0xc]; F32 r; };

// Script (sphere): 1 if the caller's squared XZ distance to the sphere centre is below
// radius + 0.5 (radius not squared, as in the original).
extern "C" void Fighter__DragonBreathHit(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    Sphere* s = (Sphere*)ts_PopInt(a, b);
    Vec3f p = F(Vec3f, self, 0x34);
    Vec3f* pp = &p;
    pp->y = lbl_803466AC[0];
    Vec3f q = s->c;
    Vec3f* pq = &q;
    pq->y = lbl_803466AC[0];
    Vec3f d = *pp - q;
    ts_PushInt(a, b, (d * d).Ref().Sum() < s->r + lbl_803466B0[0]);
}
