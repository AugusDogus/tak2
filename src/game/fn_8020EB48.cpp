#include "port/types.h"
struct M { F32 m[4][4]; };
struct V3 { F32 x, y, z; };
extern "C" {
extern F32 lbl_80406F68;   // pi
float asinf(float);
float atan2f(float, float);
}
static inline float Atan2(float y, float x) {
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (y > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
extern "C" int fn_8020EB48(M* m, V3* out) {
    S16 unused[3];   // never used; reserves the retail frame
    if (m->m[2][1] > 1.0f) return 0;
    float p = asinf(-m->m[2][1]);
    float yaw = Atan2(m->m[2][0], m->m[2][2]);
    float roll = Atan2(m->m[0][1], m->m[1][1]);
    out->x = p;
    out->y = yaw;
    out->z = roll;
    return 1;
}
