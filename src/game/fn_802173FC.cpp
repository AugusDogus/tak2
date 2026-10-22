#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
struct V3 { F32 x, y, z; };
struct O {
    char pad[0x10];
    S32 mode;
    V3 a, b, c;
    char e38[4];
};
extern "C" void fn_8021428C(V3*, V3*, char*, int);
extern "C" void fn_802173FC(O* o, int arg) {
    V3 v;
    if (o->mode == 0) {
        V3 t = o->a;
        V3 s(t);
        s.x = t.x + o->b.x;
        s.y = t.y + o->b.y;
        s.z = t.z + o->b.z;
        v = s;
    } else if (o->mode == 1) {
        v = o->c;
    }
    fn_8021428C(&o->a, &v, o->e38, arg);
}
