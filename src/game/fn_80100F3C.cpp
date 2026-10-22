// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_VRET=0x92300000
// ppcdiff-run: --sane PPC_VRET=0x92300000 PPC_POKE=a1+0x2c=0x40000000,a1+0x34=0x40400000,0x92300000=0x40000000,0x92300008=0x40400000
// ppcdiff-run: --sane PPC_VRET=0x92300000 PPC_POKE=a1+0x2c=0x40800000,a1+0x34=0x40400000,0x92300000=0x40000000,0x92300008=0x40400000
// ppcdiff-run: --sane PPC_VRET=0x92300000 PPC_POKE=a1+0x2c=0x3f800000,a1+0x34=0x40400000,0x92300000=0x40000000,0x92300008=0x40400000
// ppcdiff-run: --sane PPC_VRET=0x92300000 PPC_FEWVALS=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern const F32 lbl_80406F68;           // pi
float fn_8018C24C(float, float);         // atan2
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
struct Target { char pad[0x30]; VS8(a) VS2(b) virtual Vec3f* Centre(); };
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (OLe(x, 0.0f)) return -lbl_80406F68 * 0.5f;
        return lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
// Swing the camera position (s+0x2c) around its target's centre (virtual slot 10 of the object +0x10) to the given
// yaw: the offset from the centre is turned about the vertical axis by yaw minus its current heading.
extern "C" void fn_80100F3C(char* s, float yaw)
{
    float px = F(F32, s, 0x2c), py = F(F32, s, 0x30), pz = F(F32, s, 0x34);
    Vec3f* c = F(GP(Target), s, 0x10)->Centre();
    float dx = px - c->x, dy = py - c->y, dz = pz - c->z;
    float a = yaw - Atan2(dx, dz);
    float sn = fn_8018D424(a);
    float cs = fn_8018D25C(a);
    float nz = dx * -sn + dz * cs;
    float nx = dx * cs + dz * sn;
    c = F(GP(Target), s, 0x10)->Centre();
    float ox = c->x + nx, oy = c->y + dy, oz = c->z + nz;
    F(F32, s, 0x2c) = ox;
    F(F32, s, 0x34) = oz;
    F(F32, s, 0x30) = oy;
}
