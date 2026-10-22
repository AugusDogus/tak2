#include "port/types.h"
#include "math/vec.h"
struct S { char pad[0x10]; Vec3f v; };
struct O {
    char pad[4];
    GP(void) vp4;
    char pad2[0x60 - 8];
    F32 f60;
    S32 i64;
    F32 f68;
    S32 i6c;
    F32 f70, f74;
    char sub78[4];
};
extern "C" {
extern char lbl_80382418[];
extern F32 lbl_80381D7C[];
extern F32 lbl_80381D80[];
void fn_802C401C(O*, int, S*);
void fn_80265600(char*, int);
float fabsf(float);
}
extern "C" O* fn_802656C0(O* o, int a, S* s, int d, int e, float f1, float f2) {
    fn_802C401C(o, a, s);
    o->i64 = d;
    o->f68 = f1;
    o->vp4 = lbl_80382418;
    fn_80265600(o->sub78, e);
    o->f60 = s->v.x * s->v.y * s->v.z;
    float m = s->v.y;
    if (!(s->v.x >= m)) m = s->v.x;
    float n = s->v.z;
    if (!(m >= n)) n = m;
    float len = s->v.Length();
    float t = (len - n) * (lbl_80381D7C[0] - f2) + n;
    o->f70 = t;
    float dd = len - t;
    if (fabsf(dd) >= lbl_80381D80[0]) {
        o->i6c = 1;
        o->f74 = lbl_80381D7C[0] / dd;
    } else {
        o->i6c = 0;
    }
    return o;
}
