// ppcdiff-run: PPC_POKE=a1+0x18=8,a1+0x28=0,a1+0x34=0,a1+0x20=0x3f800000,a1+0x2c=0
// ppcdiff-run: PPC_POKE=a1+0x18=8,a1+0x28=0,a1+0x34=0,a1+0x20=0,a1+0x2c=0x3f800000
// ppcdiff-run: PPC_POKE=a1+0x18=8,a1+0x28=0,a1+0x34=0,a1+0x20=0,a1+0x2c=0
// ppcdiff-run: PPC_POKE=a1+0x18=8
// ppcdiff-run: PPC_POKE=a1+0x18=7
#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_80406F68, lbl_80406F88;
extern "C" float fn_8018C24C(float, float);
static inline float Atan2(float y, float x) {
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
struct C { char pad[0x18]; S32 mode; char p1c[4]; Vec3f a, b; char p38[0x28]; F32 yaw; };
extern "C" float fn_80102308(C* p) {
    if (p->mode == 8) {
        Vec3f d;
        d = p->a - p->b;
        return Yaw(d);
    }
    return p->yaw * lbl_80406F88;
}
