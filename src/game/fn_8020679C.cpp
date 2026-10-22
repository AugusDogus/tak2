#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"
#include "game/vtab.h"
struct OB { char pad[0x30]; VS8(a) VS3(b) virtual void S11(); VS8(c) virtual void S20(); };
struct O : OB {
    char pad2[0x21c - 0x34];
    S32 i21c, i220, i224, i228;
    char pad3[0x2c4 - 0x22c];
    Vec3f v2c4;
    Vec3f s2d0;
    char pad4[0x2e8 - 0x2dc];
    Vec3f v2e8;
    Vec3f v2f4;
};
extern "C" float lbl_8037DC1C[];
extern "C" float lbl_8037DC20[];
extern "C" void fn_80208090(O*);
extern "C" void fn_8020679C(O* o, Vec3f* d) {
    Vec3f v(d->x * o->s2d0.x, d->y * o->s2d0.y, d->z * o->s2d0.z);
    o->v2c4 = v;
    int nz = 0;
    if (o->v2c4.x != lbl_8037DC1C[0] || o->v2c4.y != lbl_8037DC1C[0] || o->v2c4.z != lbl_8037DC1C[0]) nz = 1;
    o->i21c = nz;
    int zz = 0;
    if (o->v2c4.x == lbl_8037DC20[0] || o->v2c4.y == lbl_8037DC20[0] || o->v2c4.z == lbl_8037DC20[0]) zz = 1;
    o->i220 = zz;
    o->S11();
    float k = lbl_8037DC20[0];
    o->v2e8.x = k; o->v2e8.z = k; o->v2e8.y = k;
    o->v2f4.x = k; o->v2f4.z = k; o->v2f4.y = k;
    o->i228 = 0;
    o->i224 = 0;
    fn_80208090(o);
    o->S20();
}
