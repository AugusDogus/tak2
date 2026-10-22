#include "port/types.h"
#include "math/vec.h"
struct Bx { Vec3f mn, mx; };
struct O { char pad[0x28]; Bx bx; };
extern "C" void fn_8027B758(O* o, Vec3f* a, Vec3f* b, int flag) {
    if (flag) {
        float mx_ = o->bx.mn.x; if (a->x < mx_) mx_ = a->x;
        float my_ = o->bx.mn.y; if (a->y < my_) my_ = a->y;
        float mz_ = o->bx.mn.z; if (a->z < mz_) mz_ = a->z;
        Vec3f t(mx_, my_, mz_);
        *a = t;
        float Mx = o->bx.mx.x; if (b->x > Mx) Mx = b->x;
        float My = o->bx.mx.y; if (b->y > My) My = b->y;
        float Mz = o->bx.mx.z; if (b->z > Mz) Mz = b->z;
        Vec3f t2(Mx, My, Mz);
        *b = t2;
    } else {
        *a = o->bx.mn;
        *b = o->bx.mx;
    }
}
