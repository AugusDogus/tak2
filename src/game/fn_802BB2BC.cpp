#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Ob { char pad[4]; V3 p; char pad2[0x24 - 0x10]; V3 q; };
extern "C" {
extern S32 lbl_8040584C;
extern S32 lbl_80405850;
extern GP(Ob) lbl_803DAA34[];
extern F32 lbl_803D5FB8[];
}
extern "C" void fn_802BB2BC(void)
{
    int n = lbl_8040584C;
    if (n > 0) {
        GP(Ob)* pp = lbl_803DAA34;
        F32* m = lbl_803D5FB8;
        do {
            Ob* o = *pp;
            pp++;
            float x = o->p.x;
            float y = o->p.y;
            float z = o->p.z;
            o->q = V3(x * m[0] + y * m[4] + z * m[8], x * m[1] + y * m[5] + z * m[9], x * m[2] + y * m[6] + z * m[10]);
        } while (--n);
    }
    lbl_80405850 = 1;
}
