#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
#include "game/vtab.h"
struct TypeId { U32 value, mask; };
struct P { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS6(f) virtual void V46(Vec3f* v); virtual void V47(); };
struct A { char pad[0x14]; GP(P) p; GP(P) q; };
extern "C" {
extern TypeId lbl_803C5D0C[];
extern S32 lbl_80407084; extern S32 lbl_80407088;
int fn_802C1648(A*, Vec3f*, Vec3f*);
void fn_802C217C(A*, Vec3f*, Vec3f*, F32*, F32*);
void fn_801B3174(char*, char*, Vec3f*, Vec3f*);
}
extern "C" int fn_801B0F2C(void* self, U32* msg, A* a, S32* o1, S32* o2) {
    if ((*msg & lbl_803C5D0C[0].mask) != lbl_803C5D0C[0].value) return 0;
    Vec3f p0;
    Vec3f p1;
    float s;
    float t;
    int r;
    if (!fn_802C1648(a, &p0, &p1)) {
        r = lbl_80407084;
    } else {
        fn_802C217C(a, &p0, &p1, &s, &t);
        P* pb = a->q;
        P* pa = a->p;
        { Vec3f w = p1 * s; pa->V46(&w); }
        { Vec3f w = p1 * -t; pb->V46(&w); }
        pa->V47();
        pb->V47();
        fn_801B3174((char*)pa + 0x190, pb ? (char*)pb + 0x190 : 0, &p0, &p1);
        r = lbl_80407088;
    }
    *o1 = r;
    *o2 = r;
    return 1;
}
