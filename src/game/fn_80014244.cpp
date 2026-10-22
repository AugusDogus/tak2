#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* fn_801D5FBC(void*, void*, int);   // script object argument
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_80093A50(void* self, Vec3f* target, int mode, float time);  // move to
}
struct Rot {                             // object +0x40 rotation matrix
    F32 m[9];
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) {
    Vec3f r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

// Script (object, steps, width, time): move the caller (mode 1) to a point beside the object:
// steps * width along the side axis of its flattened facing.
extern "C" void fn_80014244(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    char* o = fn_801D5FBC(a, b, 0);
    int n = fn_802AB650(a, b);
    float w = fn_802AB6B8(a, b);
    float t = fn_802AB6B8(a, b);
    Vec3f up(0.0f, 1.0f, 0.0f);
    Vec3f* pu = &up;
    Vec3f pos = F(Vec3f, o, 0x34);
    Vec3f fwd = ((Rot*)(o + 0x40))->Fwd();
    Vec3f* pf = &fwd;
    pf->y = 0.0f;
    fwd.Normalize();
    Vec3f side;
    side = Cross(fwd, *pu);
    *pf = side * w * (float)n;
    Vec3f target = pos + fwd;
    fn_80093A50(self, &target, 1, t);
}
