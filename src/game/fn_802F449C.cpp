#include "port/types.h"
struct Vec3 { F32 x, y, z; void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct Mtx33 {
    F32 m[9];
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
};
struct O {
    char pad[0x30]; Vec3 a, b, c, d; Mtx33 m; Vec3 e; S32 s90;
};
extern "C" void fn_802F449C(O* o) {
    o->a.Zero(); o->b.Zero(); o->c.Zero(); o->d.Zero();
    o->m.SetIdentity();
    o->e.Zero();
    o->s90 = 0;
}
