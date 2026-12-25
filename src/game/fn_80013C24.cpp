#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void*, void*);
void fn_80093A50(void* self, Vec3f* target, int mode, float time);  // move to
}

// Script (x, y, z, time): move the caller to (x, y, z) within time (mode 1).
extern "C" void Fighter__LobWeaponAtTarget(char* a, void* b) {
    Vec3f p;
    Vec3f* pp = &p;
    pp->x = ts_PopFloat(a, b);
    pp->y = ts_PopFloat(a, b);
    pp->z = ts_PopFloat(a, b);
    float t = ts_PopFloat(a, b);
    fn_80093A50(F(void*, a, 0xc8), pp, 1, t);
}
