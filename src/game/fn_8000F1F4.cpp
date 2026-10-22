#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern S32 lbl_80405F88;              // random seed
float fn_801CDFCC(S32* seed, float lo, float hi);    // random float in [lo, hi]
int fn_8028DAB4(const char* name, Vec3f* pos, Vec3f* vel, int, int, int, int, float, float);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
}

// Script: spawn a StinkFly near the caller (within 0.4 horizontally, 0.5 above) with a random
// velocity; returns the spawn and its offset from the caller.
extern "C" void fn_8000F1F4(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    Vec3f p = F(Vec3f, self, 0x34);
    Vec3f* pp = &p;
    float r = 0.4f;
    float x = fn_801CDFCC(&lbl_80405F88, pp->x - r, pp->x + r);
    float y = fn_801CDFCC(&lbl_80405F88, pp->y - r, pp->y + r);
    float z = fn_801CDFCC(&lbl_80405F88, pp->z - r, pp->z + r);
    y += 0.5f;
    Vec3f s(x, y, z);
    Vec3f v;
    v.x = fn_801CDFCC(&lbl_80405F88, -1.0f, 1.0f);
    v.y = fn_801CDFCC(&lbl_80405F88, -1.0f, 1.0f);
    v.z = fn_801CDFCC(&lbl_80405F88, -1.0f, 1.0f);
    int fly = fn_8028DAB4("StinkFly", &s, &v, 0, 0, 0, 0, 1.0f, 1.0f);
    x -= pp->x;
    y -= pp->y;
    z -= pp->z;
    fn_802AB564(a, b, fly);
    fn_802AB5A4(a, b, x);
    fn_802AB5A4(a, b, y);
    fn_802AB5A4(a, b, z);
}
