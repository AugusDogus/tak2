#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern const F32 lbl_803466AC[];            // 0.0f
extern const F32 lbl_803466B0[];            // 0.5f
char* fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
}
struct Sphere { Vec3f c; char pad[0xc]; F32 r; };

// Script (sphere): 1 if the caller's squared XZ distance to the sphere centre is below
// radius + 0.5 (radius not squared, as in the original).
extern "C" void fn_80014928(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    Sphere* s = (Sphere*)fn_802AB650(a, b);
    Vec3f p = F(Vec3f, self, 0x34);
    Vec3f* pp = &p;
    pp->y = lbl_803466AC[0];
    Vec3f q = s->c;
    Vec3f* pq = &q;
    pq->y = lbl_803466AC[0];
    Vec3f d = *pp - q;
    fn_802AB564(a, b, (d * d).Ref().Sum() < s->r + lbl_803466B0[0]);
}
