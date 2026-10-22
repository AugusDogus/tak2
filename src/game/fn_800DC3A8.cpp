#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_8035D3C0[];
extern "C" F32 lbl_8035D3C4[];
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { return Vec3f(a.y * b.z - a.z * b.y, b.x * a.z - a.x * b.z, a.x * b.y - a.y * b.x); }
extern "C" void fn_800DC3A8(char* p, Vec3f* a, Vec3f* b) { F32* m = (F32*)(p + 0xc4); float one = lbl_8035D3C0[0], z = lbl_8035D3C4[0]; m[0] = one; m[15] = one; m[14] = z; m[1] = z; m[2] = z; m[3] = z; m[4] = z; m[6] = z; m[7] = z; m[8] = z; m[9] = z; m[11] = z; m[12] = z; m[13] = z; m[5] = one; m[10] = one; Vec3f c = Cross(*a, *b); m[0] = c.x; m[1] = c.y; m[2] = c.z; m[4] = a->x; m[5] = a->y; m[6] = a->z; m[8] = b->x; m[9] = b->y; m[10] = b->z; }
