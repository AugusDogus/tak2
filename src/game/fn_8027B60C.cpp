#include "port/types.h"
#include "math/vec.h"
struct Bx { Vec3f mn, mx; };
struct O { char pad[0x28]; Bx bx; };
extern "C" void fn_8027B60C(O* o, Vec3f* p, int flag) {
    if (flag) {
        float x = p->x; if (o->bx.mn.x < x) x = o->bx.mn.x;
        float y = p->y; if (o->bx.mn.y < y) y = o->bx.mn.y;
        float z = p->z; if (o->bx.mn.z < z) z = o->bx.mn.z;
        Vec3f t(x, y, z);
        o->bx.mn = t;
        float x2 = p->x; if (o->bx.mx.x > x2) x2 = o->bx.mx.x;
        float y2 = p->y; if (o->bx.mx.y > y2) y2 = o->bx.mx.y;
        float z2 = p->z; if (o->bx.mx.z > z2) z2 = o->bx.mx.z;
        Vec3f t2(x2, y2, z2);
        o->bx.mx = t2;
    } else {
        o->bx.mn = *p;
        o->bx.mx = *p;
    }
}
