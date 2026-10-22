#include "port/types.h"
struct O {
    F32 m[16];
    F32 v40[3];
    F32 r[9];
    S32 i70, i74, i78;
    GP(void) vp7c;
    S32 i80, i84;
    F32 f88, f8c;
    S32 i90;
    char pad[0xd4 - 0x94];
    S32 id4;
    char pad2[0xdc - 0xd8];
    S32 idc;
};
extern "C" {
extern char lbl_80345390[];
extern char lbl_8037F5E8[];
extern F32 lbl_8037EFF0[];
extern F32 lbl_8037EFF4[];
extern F32 lbl_8037EFF8[];
void fn_802152D8(O*);
}
extern "C" O* fn_80214700(O* o) {
    int z = 0;
    o->vp7c = lbl_80345390;
    o->i70 = z;
    o->vp7c = lbl_8037F5E8;
    o->i80 = z;
    o->i74 = z;
    o->i78 = z;
    float zf = lbl_8037EFF4[0];
    o->f8c = zf;
    o->f88 = lbl_8037EFF0[0];
    o->idc = z;
    o->i84 = z;
    o->i90 = z;
    fn_802152D8(o);
    o->id4 = 1;
    float one = lbl_8037EFF8[0];
    o->m[1] = zf; o->m[0] = one; o->m[2] = zf; o->m[3] = zf;
    o->m[4] = zf; o->m[5] = one; o->m[6] = zf; o->m[7] = zf;
    o->m[8] = zf; o->m[9] = zf; o->m[10] = one; o->m[11] = zf;
    o->m[12] = zf; o->m[13] = zf; o->m[14] = zf; o->m[15] = one;
    o->v40[0] = zf; o->v40[2] = zf; o->v40[1] = zf;
    o->r[0] = one; o->r[8] = one; o->r[7] = zf; o->r[1] = zf; o->r[2] = zf; o->r[3] = zf;
    o->r[4] = one; o->r[5] = zf; o->r[6] = zf;
    return o;
}
