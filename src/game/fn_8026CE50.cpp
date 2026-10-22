#include "port/types.h"
#include "math/vec.h"
struct E { GP(Vec3f) p0; char pad[4]; Vec3f v8; char pad2[0x18 - 0x14]; F32 f18; char pad3[0x1c - 0x1c]; };
struct O {
    char pad[0x24];
    GP(E) arr;
    char pad2[0x30 - 0x28];
    Vec3f v30;
    char pad3[0x40 - 0x3c];
    F32 f40;
    char pad4[0x50 - 0x44];
    S32 i50;
};
extern "C" {
extern GP(void) lbl_804057B0;
void fn_801BCD70(void*);
void fn_801BCE44(void*);
int fn_8026DE20(O*, float);
}
extern "C" Vec3f fn_8026CE50(O* o, float t) {
    fn_801BCD70(lbl_804057B0);
    if (o->f40 != t) {
        int k = fn_8026DE20(o, t);
        o->f40 = t;
        o->i50 = k;
        E* e = &o->arr[k];
        Vec3f d = e->v8 * (t - e->f18);
        Vec3f s = *e->p0 + d;
        o->v30 = s;
        Vec3f c = s;
    }
    fn_801BCE44(lbl_804057B0);
    return o->v30;
}
