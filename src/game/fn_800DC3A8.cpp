#include "port/types.h"
#include "math/vec.h"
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

struct Mtx44 {
    F32 m[4][4];
    void Identity() {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetX(const Vec3f& v) { m[0][0] = v.x; m[0][1] = v.y; m[0][2] = v.z; }
    void SetY(const Vec3f& v) { m[1][0] = v.x; m[1][1] = v.y; m[1][2] = v.z; }
    void SetZ(const Vec3f& v) { m[2][0] = v.x; m[2][1] = v.y; m[2][2] = v.z; }
};
struct Obj { char pad[0xc4]; Mtx44 m; };

// Set the object's matrix (+0xc4) to the basis (a x b, a, b).
extern "C" void fn_800DC3A8(Obj* p, Vec3f* a, Vec3f* b) {
    p->m.Identity();
    p->m.SetX(Cross(*a, *b));
    p->m.SetY(*a);
    p->m.SetZ(*b);
}
