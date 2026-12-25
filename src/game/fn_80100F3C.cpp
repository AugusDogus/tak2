// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_VRET=0x92300000
// ppcdiff-run: --sane PPC_VRET=0x92300000 PPC_POKE=a1+0x2c=0x40000000,a1+0x34=0x40400000,0x92300000=0x40000000,0x92300008=0x40400000
// ppcdiff-run: --sane PPC_VRET=0x92300000 PPC_POKE=a1+0x2c=0x40800000,a1+0x34=0x40400000,0x92300000=0x40000000,0x92300008=0x40400000
// ppcdiff-run: --sane PPC_VRET=0x92300000 PPC_POKE=a1+0x2c=0x3f800000,a1+0x34=0x40400000,0x92300000=0x40000000,0x92300008=0x40400000
// ppcdiff-run: --sane PPC_VRET=0x92300000 PPC_FEWVALS=2
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
float fn_8018C24C(float, float);         // atan2
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
struct Target { char pad[0x30]; VS8(a) VS2(b) virtual Vec3f* Centre(); };
struct Cam { char pad[0x10]; GP(Target) target; char p14[0x18]; Vec3f eye; };
static inline float Atan2(float y, float x) {
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
struct Rot33 : Mtx33 {
    void SetRotY(float a) {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0] = c;    m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s;    m[7] = 0.0f; m[8] = c;
    }
};
// Swing the camera position around its target's centre to the given yaw: the offset from the centre is turned
// about the vertical axis by yaw minus its current heading.
extern "C" void fn_80100F3C(Cam* s, float yaw)
{
    Vec3f d = s->eye;
    d -= *s->target->Centre();
    Rot33 m;
    m.SetRotY(yaw - Yaw(d));
    d = d * m;
    s->eye = *s->target->Centre();
    s->eye += d;
}
