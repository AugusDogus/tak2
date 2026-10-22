#include "port/types.h"
// ppcdiff-run: --sane PPC_ARGS=f1=1.0,f2=2.0 PPC_POKE=a1+0=0x3f800000,a1+8=0x40000000
// ppcdiff-run: --sane PPC_ARGS=f1=1.0,f2=2.0 PPC_POKE=a1+0=0x40400000,a1+8=0x40000000
// ppcdiff-run: --sane PPC_ARGS=f1=1.0,f2=2.0 PPC_POKE=a1+0=0,a1+8=0x40000000
// ppcdiff-run: --sane PPC_ARGS=f1=1.0,f2=2.0 PPC_POKE=a1+0=0x3f800000,a1+8=0x40400000
// ppcdiff-run: --sane PPC_ARGS=f1=1.0,f2=2.0 PPC_POKE=a1+0=0x40400000,a1+8=0x40400000
// ppcdiff-run: --sane PPC_ARGS=f1=1.0,f2=2.0 PPC_POKE=a1+0=0x40400000,a1+8=0x40000000
// ppcdiff-run: --sane PPC_ARGS=f1=5.0,f2=2.0 PPC_POKE=a1+0=0x3f800000,a1+8=0x40000000
// ppcdiff-run: --sane PPC_ARGS=f1=1.0,f2=2.0 PPC_POKE=a1+0=0x3f800000,a1+8=0x40400000
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
float fn_8018C24C(float, float);         // atan2f
extern F32 lbl_80406F68;               // pi
extern F32 lbl_80406F6C;               // 2 pi
extern F32 lbl_80406F8C;               // radians to degrees
}
static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float Sane(float a) {
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    return a;
}
static inline float WrapPi(float a) {
    float pi = lbl_80406F68;
    while (a < -pi) a += lbl_80406F6C;
    while (a > pi) a -= lbl_80406F6C;
    return a;
}
// Owns .rodata 0x8035ECC4-0x8035ECD4 (0, 0.5, 1000, -1000): the literals are used only here.
// Heading in degrees from (x, z) towards the point p (written to *out; 0 when the point is at (x, z) exactly):
// the yaw of the difference plus pi, sanitised and wrapped to [-pi, pi].
extern "C" int fn_800F647C(Vec3f* p, float x, float z, F32* out)
{
    if (p->x == x && p->z == z) return 0;
    float a = Atan2(p->x - x, p->z - z);
    a = a + lbl_80406F68;
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    a = WrapPi(a);
    *out = a * lbl_80406F8C;
    return 1;
}
