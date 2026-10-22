#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
struct O {
    char pad[0xc8];
    F32 fc8, fcc;
    S32 i0d0;
    F32 fd4;
    char pad2[0xe8 - 0xd8];
    F32 fe8, fec, ff0, ff4, ff8, ffc;
    S32 i100;
    F32 f104;
};
extern "C" {
extern float fabsf(float);
void fn_8023C9FC(O*);
void fn_8023C9E8(O*);
}
extern "C" void fn_8023C8D4(O* o) {
    if (o->i100 == 0) {
        float dx = o->ff4 - o->fe8;
        float dy = o->ff8 - o->fec;
        float dz = o->ffc - o->ff0;
        float m = fabsf(dy);
        if (fabsf(dx) > fabsf(dy)) m = fabsf(dx);
        float n = m;
        if (!(m > fabsf(dz))) n = fabsf(dz);
        float lim = o->f104;
        if (!(n > lim)) {
            fn_8023C9FC(o);
        } else {
            float s = lim / n;
            o->ff0 = dz * s + o->ff0;
            o->fe8 = dx * s + o->fe8;
            o->fec = dy * s + o->fec;
        }
    }
    if (o->i0d0 == 0) {
        float d = o->fcc - o->fc8;
        float w = o->fd4;
        if (!(d >= -w)) {
            o->fc8 = o->fc8 - w;
        } else if (d > w) {
            o->fc8 = o->fc8 + w;
        } else {
            fn_8023C9E8(o);
        }
    }
}
