// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_VRET=0x92300000
// ppcdiff-run: --sane PPC_VRET=0x92300000 PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_VRET=0x92300000 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_VRET=0x92300000 PPC_POKE=0x92300024=0x92400000,0x92400000=0x3f800000,0x92400008=0x40000000,a1+0x34=0x3f800000,a1+0x3c=0x40000000
// ppcdiff-run: --sane PPC_VRET=0x92300000 PPC_POKE=0x92300024=0x92400000,0x92400000=0x3f800000,0x92400008=0x40000000,a1+0x34=0x40400000,a1+0x3c=0x40000000
// ppcdiff-run: --sane PPC_VRET=0x92300000 PPC_POKE=0x92300024=0x92400000,0x92400000=0x3f800000,0x92400008=0x40000000,a1+0x34=0xc0400000,a1+0x3c=0x40000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern const F32 lbl_80406F68;           // pi
float fn_8018C24C(float, float);         // atan2
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
struct Body { VS8(a) VS6(b) virtual char* Shape(); };
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (OLe(x, 0.0f)) return -lbl_80406F68 * 0.5f;
        return lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
// Launch object `b` relative to `a`: its velocity (+0x64) becomes (0, 3, -10) turned about the vertical axis
// by the heading from b's shape position to a.
extern "C" void fn_800ACFC4(char* a, char* b)
{
    char* pb = F(GP(char), ((Body*)(b + 0x190))->Shape(), 0x24);
    float dx = F(F32, a, 0x34) - F(F32, pb, 0);
    float dz = F(F32, a, 0x3c) - F(F32, pb, 8);
    float yaw = Atan2(dx, dz);
    float sn = fn_8018D424(yaw);
    float cs = fn_8018D25C(yaw);
    volatile float zero = 0.0f;
    float x = zero, m1 = zero, m3 = zero, m5 = zero, m7 = zero;
    float vx = sn * -10.0f + (x * cs + m3 * 3.0f);
    float vy = m7 * -10.0f + (x * m1 + 1.0f * 3.0f);
    float vz = cs * -10.0f + (x * -sn + m5 * 3.0f);
    F(F32, b, 0x64) = vx;
    F(F32, b, 0x6c) = vz;
    F(F32, b, 0x68) = vy;
}
