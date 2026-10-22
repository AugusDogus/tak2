#include "port/types.h"
#include "math/vec.h"
struct Q { Vec3f v; F32 w; };
extern "C" float lbl_8037ED84[];
extern "C" float lbl_8037ED88[];
extern "C" float lbl_8037ED8C[];
extern "C" int fn_8020F15C(Q* q) {
    Vec3f c;
    float len = fn_8018CF54((q->v * q->v).Ref().Sum() + q->w * q->w);
    if (len < lbl_8037ED84[0] && len > lbl_8037ED88[0]) return 0;
    float inv = lbl_8037ED8C[0] / len;
    Vec3f t = q->v * inv;
    q->w = q->w * inv;
    c = t;
    q->v = t;
    return 1;
}
