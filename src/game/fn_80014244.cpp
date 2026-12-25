#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* ts_PopActor(void*, void*, int);   // script object argument
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void fn_80093A50(void* self, Vec3f* target, int mode, float time);  // move to
}
struct Rot {                             // object +0x40 rotation matrix
    F32 m[9];
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
// Cross product as cofactors. The value-returning getters and the negated middle term are what
// the original has: they decide the store addressing and the order of the products.
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b) {
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) {
    Vec3f r;
    SetCross(r, a, b);
    return r;
}

// Script (object, steps, width, time): move the caller (mode 1) to a point beside the object:
// steps * width along the side axis of its flattened facing.
extern "C" void Fighter__LobWeaponSpreadAtTarget(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    char* o = ts_PopActor(a, b, 0);
    int n = ts_PopInt(a, b);
    float w = ts_PopFloat(a, b);
    float t = ts_PopFloat(a, b);
    Vec3f up(0.0f, 1.0f, 0.0f);
    Vec3f pos = F(Vec3f, o, 0x34);
    Vec3f fwd = ((Rot*)(o + 0x40))->Fwd();
    Vec3f* pf = &fwd;
    pf->y = 0.0f;
    fwd.Normalize();
    Vec3f side = Cross(fwd, up);
    fwd = side * w * (float)n;
    Vec3f target = pos + fwd;
    fn_80093A50(self, &target, 1, t);
}
