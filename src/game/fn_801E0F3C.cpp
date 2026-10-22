#include "port/types.h"
extern "C" float lbl_8037CA64[];
#define VEC_ONE lbl_8037CA64[0]
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
}
extern "C" void fn_801E0F3C(void* a, void* b) {
    Vec3f v;
    Vec3f* p = &v;
    v.x = fn_802AB6B8(a, b);
    Vec3f* q = p;
    p->y = fn_802AB6B8(a, b);
    p->z = fn_802AB6B8(a, b);
    p->Normalize();
    fn_802AB5A4(a, b, q->z);
    fn_802AB5A4(a, b, q->y);
    fn_802AB5A4(a, b, v.x);
}
