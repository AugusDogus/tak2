#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct Mtx44 { F32 m[4][4]; };
extern "C" {
extern const F32 lbl_8034BBE8[];      // 0.0
extern const F32 lbl_8034BBEC[];      // -1.0
void fn_800399C8(char*);
extern Vec3f lbl_803BF138;              // the axis (guarded function-local static of the original)
extern S32 lbl_80405B6C;                // its guard
}
static inline Vec3f XformDir(const Vec3f& v, const Mtx44* m) {
    return Vec3f(v.x * m->m[0][0] + v.y * m->m[1][0] + v.z * m->m[2][0],
                 v.x * m->m[0][1] + v.y * m->m[1][1] + v.z * m->m[2][1],
                 v.x * m->m[0][2] + v.y * m->m[1][2] + v.z * m->m[2][2]);
}

// Rebuild the world matrix and store its forward axis (local -z) in +0x68 (light direction).
// The original's axis is a guarded function-local static (lbl_803BF138, guard lbl_80405B6C), used here at its own address.
extern "C" void fn_80039F18(char* p) {
    fn_800399C8(p);
    if (!lbl_80405B6C) {
        lbl_80405B6C = 1;
        lbl_803BF138 = Vec3f(lbl_8034BBE8[0], lbl_8034BBE8[0], lbl_8034BBEC[0]);
    }
    Vec3f d = (F(Vec3f, p, 0x68) = XformDir(lbl_803BF138, &F(Mtx44, p, 0xd4)));
}
