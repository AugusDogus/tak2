#include "port/types.h"
struct V3 { F32 x, y, z; void Set(float a){ x=a; y=a; z=a; } };
struct O;
extern "C" {
extern F32 lbl_80381E48[];
extern F32 lbl_80381E4C[];
extern char lbl_803824C8[];
O* fn_80268384(O*, int, int);
O* fn_8026837C(O*);
void* fn_802640DC(O*);
float fn_80263F58(void*);
float fn_80263F60(void*);
}
struct O {
    char pad[0x38];
    F32 f38, f3c;
    char pad2[0x54 - 0x40];
    GP(void) vp;
    V3 v58;
    V3 v64;
    S32 i70, i74;
    V3 v78;
    V3 v84;
    F32 f90, f94;
    F32 f98, f9c, fa0, fa4, fa8, fac;
    S32 ib0;
};
extern "C" O* Voice3D__Construct(O* o, int pa4, int pa5) {
    fn_80268384(o, pa4, pa5);
    o->vp = lbl_803824C8;
    float z = lbl_80381E48[0];
    o->v58.Set(z);
    o->v64.Set(z);
    o->i70 = 0; o->i74 = 0;
    o->v78.Set(z);
    o->v84.Set(z);
    float k = lbl_80381E4C[0];
    o->f98 = z; o->f9c = z; o->fa0 = z; o->fa4 = z;
    o->fa8 = k;
    o->fac = k;
    o->ib0 = 1;
    o->f38 = fn_80263F58(fn_802640DC(fn_8026837C(o)));
    o->f3c = fn_80263F60(fn_802640DC(fn_8026837C(o)));
    o->f90 = z; o->f94 = z;
    return o;
}
