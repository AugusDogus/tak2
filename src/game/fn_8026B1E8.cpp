#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
struct Mt { F32 m[16]; };
extern "C" {
extern F32 lbl_80381F28[];
float fn_8026B89C(Mt*, float, float, float);
float fn_8026B8F0(Vec3f*, float);
}
extern "C" int fn_8026B1E8(Mt* m, Vec3f* v, float a, float b, float c, F32* o1, F32* o2) {
    Vec3f w(v->x * m->m[0] + v->y * m->m[4] + v->z * m->m[8] + m->m[12],
            v->x * m->m[1] + v->y * m->m[5] + v->z * m->m[9] + m->m[13],
            v->x * m->m[2] + v->y * m->m[6] + v->z * m->m[10] + m->m[14]);
    float len = w.Length();
    int r = len <= c;
    if (r) {
        *o2 = fn_8026B89C(m, len, b, c);
        *o1 = fn_8026B8F0(&w, a);
    } else {
        *o2 = lbl_80381F28[0];
        *o1 = lbl_80381F28[0];
    }
    return r;
}
