// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=0
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
struct Mtx33 { F32 m[3][3]; };
struct Vec3f {
    F32 x, y, z;
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};
extern "C" {
extern F32 lbl_80406F68;                 // pi
float fn_8018C020(float);                // asinf
float fn_8018C24C(float, float);         // atan2f
}
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (y > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}
struct Mtx44 { F32 m[4][4]; };
// Euler angles of the rotation; fails when the pitch is not defined.
extern "C" int fn_8020D0D8(Mtx44* m, Vec3f* out)
{
    short angles[3];                     // unused; the original frame has room for one small local that nothing touches
    if (!(m->m[1][3] <= 1.0f)) return 0;
    out->Set(fn_8018C020(-m->m[1][3]), Atan2(m->m[1][2], m->m[2][0]), Atan2(m->m[0][1], m->m[1][0]));
    return 1;
}
