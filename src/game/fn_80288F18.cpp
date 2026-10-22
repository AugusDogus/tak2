#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
#include "math/vec.h"
struct O {
    Vec3f v0;
    char pad[0x18 - 0xc];
    Vec3f v18;
    F32 f24, f28, f2c, f30, f34, f38;
    char pad2[0x44 - 0x3c];
    unsigned char fl;
};
extern "C" float lbl_80383A50[];
extern "C" float lbl_80383A54[];
extern "C" float lbl_80383A58[];
extern "C" float fn_8018D424(float);
extern "C" void fn_80288F18(O* o) {
    float k = lbl_80383A50[0];
    if (o->fl & 1) {
        if (o->f24 == lbl_80383A54[0]) {
            k = o->f34 * fn_8018D424(o->f28) + o->f30;
        } else {
            float s1 = fn_8018D424(o->f28);
            float s2 = fn_8018D424(o->f24 * (o->f28 - o->f24));
            float t = (s1 + s2) * lbl_80383A58[0];
            k = o->f34 * t + o->f30;
        }
    }
    k = k * o->f38;
    Vec3f t(o->v18.x * k, o->v18.y * k, o->v18.z * k);
    Vec3f c = o->v18;
    o->v0 = t;
}
