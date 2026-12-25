#include "port/types.h"
struct Vec3f {
    F32 x, y, z;
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};
struct Plane {
    Vec3f n;
    F32 d;
};
struct O {
    char pad[0x1c];
    F32 f1c;
    char pad2[0x40];
    Plane a;
    Plane b;
    char pad3[0x140];
    S32 c0, c4;
};
extern "C" void fn_802709EC(O* o, int on, float f1, float f2)
{
    if (on) {
        if (!(f2 >= -o->f1c)) {
            o->a.n.Set(0.0f, 0.0f, -1.0f);
            o->a.d = -f2;
            o->c0 = 1;
        } else {
            o->c0 = 0;
        }
        o->b.n.Set(0.0f, 0.0f, 1.0f);
        o->b.d = f1;
        o->c4 = 1;
    } else {
        o->c0 = 0;
        o->c4 = 0;
    }
}
