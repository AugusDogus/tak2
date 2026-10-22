#include "port/types.h"
extern "C" { extern const F32 lbl_8038A458[]; extern const F32 lbl_8038A45C[]; }
struct V { F32 x, y, z; };
struct O { char pad[0x30]; V a, b, c, d; F32 m[9]; V e; S32 s90; };
extern "C" void fn_802F449C(O* o) {
    float z = lbl_8038A458[0];
    V* pa = &o->a; V* pb = &o->b; V* pc = &o->c; V* pd = &o->d;
    o->a.x = z; pa->y = z; pa->z = z;
    o->b.x = z; pb->y = z; pb->z = z;
    o->c.x = z; pc->y = z; pc->z = z;
    o->d.x = z; pd->y = z; pd->z = z;
    float one = lbl_8038A45C[0];
    F32* m = o->m;
    V* pe = &o->e;
    m[0] = one; m[8] = one; m[1] = z; m[2] = z; m[3] = z; m[4] = one; m[5] = z; m[6] = z; m[7] = z;
    o->e.x = z; pe->y = z; pe->z = z;
    o->s90 = 0;
}
