#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
    V3 Set(float a, float b, float c) { x = a; y = b; z = c; return *this; }
};
struct Ob { char pad[4]; V3 p; char pad2[0x24 - 0x10]; V3 q; };
struct M4 { F32 m[16];
    void Xf(V3& d, const V3& s) { d.Set(s.x * m[0] + s.y * m[4] + s.z * m[8], s.x * m[1] + s.y * m[5] + s.z * m[9], s.x * m[2] + s.y * m[6] + s.z * m[10]); }
};
extern "C" {
extern S32 lbl_8040584C;
extern S32 lbl_80405850;
extern GP(Ob) lbl_803DAA34[];
extern M4 lbl_803D5FB8;
}
extern "C" void fn_802BB2BC(void)
{
    for (int i = 0; i < lbl_8040584C; i++) {
        Ob* o = lbl_803DAA34[i];
        lbl_803D5FB8.Xf(o->q, o->p);
    }
    lbl_80405850 = 1;
}
