#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
struct Mtx44 {
    F32 m[4][4];
};
static inline Vec3f SetRotated(Vec3f& r, const Vec3f& v, const Mtx44& w) {
    r.Set(v.x * w.m[0][0] + v.y * w.m[1][0] + v.z * w.m[2][0],
          v.x * w.m[0][1] + v.y * w.m[1][1] + v.z * w.m[2][1],
          v.x * w.m[0][2] + v.y * w.m[1][2] + v.z * w.m[2][2]);
    return r;
}
struct Light {
    char p0[0x68];
    Vec3f dir;                          // +0x68
    char p74[0x60];
    Mtx44 world;                        // +0xd4
};
extern "C" {
void fn_800399C8(Light*);
extern Vec3f lbl_803BF138;              // the axis (guarded function-local static of the original)
extern S32 lbl_80405B6C;                // its guard
}

// Rebuild the world matrix and store its forward axis (local -z) in +0x68 (light direction).
// The original's axis is a guarded function-local static (lbl_803BF138, guard lbl_80405B6C), used here at its own address.
extern "C" void fn_80039F18(Light* p) {
    fn_800399C8(p);
    if (!lbl_80405B6C) {
        lbl_803BF138.Set(0.0f, 0.0f, -1.0f);
        lbl_80405B6C = 1;
    }
    SetRotated(p->dir, lbl_803BF138, p->world);
}
