#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void*, void*);
void fn_80093A50(void* self, Vec3f* target, int mode, float time);  // move to
}

// Script (x, y, z, time): move the caller to (x, y, z) within time (mode 1).
extern "C" void fn_80013C24(char* a, void* b) {
    Vec3f p;
    Vec3f* pp = &p;
    pp->x = fn_802AB6B8(a, b);
    pp->y = fn_802AB6B8(a, b);
    pp->z = fn_802AB6B8(a, b);
    float t = fn_802AB6B8(a, b);
    fn_80093A50(F(void*, a, 0xc8), pp, 1, t);
}
