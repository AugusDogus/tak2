#include "port/types.h"
#include "math/vec.h"
struct O {
    char pad[0x13c];
    Vec3f n;
    Vec3f v;
    F32 len;
    char pad2[0x394 - 0x158];
    Vec3f src;
};
extern "C" void fn_80208090(O*);
extern "C" void fn_802054D4(O* o) {
    float mm = o->src.z;
    if (!(o->src.x >= mm)) mm = o->src.x;
    o->src.x = mm;
    o->src.z = mm;
    Vec3f t = o->src;
    Vec3f m(-o->src.x, -o->src.y, -o->src.z);
    o->n = m;
    o->v = t;
    o->len = o->v.Length();
    fn_80208090(o);
}
