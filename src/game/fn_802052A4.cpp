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
extern "C" float lbl_8037DB48[];
extern "C" void fn_80208090(O*);
extern "C" void fn_802052A4(O* o, float a) {
    o->src.y = a * lbl_8037DB48[0];
    Vec3f t = o->src;
    Vec3f m(-o->src.x, -o->src.y, -o->src.z);
    o->n = m;
    o->v = t;
    o->len = o->v.Length();
    fn_80208090(o);
}
