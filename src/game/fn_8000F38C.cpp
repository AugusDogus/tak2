#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern S32 lbl_80405F88;              // random seed
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
float fn_801CDFCC(S32* seed, float lo, float hi);    // random float in [lo, hi]
Vec3f fn_80291928(void* obj);         // position
void fn_802918DC(void* obj, Vec3f* p);  // set position
}

static inline Vec3f Add(Vec3f p, float x, float y, float z) { return Vec3f(p.x + x, p.y + y, p.z + z); }

// Script: move object arg0 to the caller's position + (arg1, arg2, arg3), easing its height a
// random 5-30% of the way there.
extern "C" void fn_8000F38C(char* a, void* b) {
    void* o = (void*)fn_802AB650(a, b);
    float dx = fn_802AB6B8(a, b);
    float dy = fn_802AB6B8(a, b);
    float dz = fn_802AB6B8(a, b);
    if (o) {
        char* self = F(char*, a, 0xc8);
        Vec3f cur = fn_80291928(o);
        Vec3f* cp = &cur;
        Vec3f t = Add(F(Vec3f, self, 0x34), dx, dy, dz);
        float h = t.y - cp->y;
        t.y = h * fn_801CDFCC(&lbl_80405F88, 0.05f, 0.3f) + cp->y;
        fn_802918DC(o, &t);
    }
}
