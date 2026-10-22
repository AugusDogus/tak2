#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_80093A50(void* self, Vec3f* target, int mode, float time);  // move to
}
struct Rot {                             // object +0x40 rotation matrix
    F32 m[9];
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) {
    return Vec3f(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

// Script (steps, width, time): move the caller to a point 50 units ahead along its flattened
// facing, shifted sideways by steps * width.
extern "C" void fn_80013C98(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    int n = fn_802AB650(a, b);
    float w = fn_802AB6B8(a, b);
    float t = fn_802AB6B8(a, b);
    Vec3f up(0.0f, 1.0f, 0.0f);
    Vec3f* pu = &up;
    Vec3f pos = F(Vec3f, self, 0x34);
    Vec3f fwd = ((Rot*)(self + 0x40))->Fwd();
    Vec3f* pf = &fwd;
    pf->y = 0.0f;
    fwd.Normalize();
    Vec3f side;
    side = Cross(fwd, *pu);
    *pf = fwd + side * w * (float)n;
    Vec3f target = pos + fwd * 50.0f;
    fn_80093A50(self, &target, 0, t);
}
