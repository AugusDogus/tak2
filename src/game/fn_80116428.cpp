// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=0x803C5D1C=0,0x803C5D20=0,0x803C5D5C=1,0x803C5D60=0
// ppcdiff-run: PPC_CMPVALS=1 PPC_FEWVALS=3 PPC_POKE=0x803C5D1C=0,0x803C5D20=0,0x803C5D5C=1,0x803C5D60=0
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1 PPC_POKE=0x803C5D1C=0,0x803C5D20=0,0x803C5D5C=1,0x803C5D60=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_801BB95C=0 PPC_POKE=0x803C5D1C=0,0x803C5D20=0,0x803C5D5C=1,0x803C5D60=0
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/array.h"
#include "game/qtree.h"
extern "C" {
extern GP(char) lbl_80405750;
}
struct TypeId2 { S32 val; S32 mask; };
extern "C" { extern TypeId2 lbl_803C5D5C[], lbl_803C5D1C[]; }

// Rebuild the list of nearby objects of p (+0x6378): everything of the quadtree within +-5 of p's
// position except the type lbl_803C5D5C; also sets the flags at +0x6390 for objects of kinds 0x27/7/0xba.
extern "C" void fn_80116428(char* p) {
    Array<GP(char)>* L = (Array<GP(char)>*)(p + 0x6378);
    if (L->data) delete L->data;
    L->cap = 0;
    L->count = 0;
    L->data = 0;
    Vec3f lo = Vec3f(-5.0f, -5.0f, -5.0f) + F(Vec3f, p, 0x34);
    Vec3f hi = Vec3f(5.0f, 5.0f, 5.0f) + F(Vec3f, p, 0x34);
    Region2 r(lo, hi);
    ObjList l = ((QTree*)(lbl_80405750 + 0x10e4))->Find(&r);
    F(S32, p, 0x6390) = 0;
    int n = l.count;
    for (int i = 0; i < n; i++) {
        char* e = l.data[i];
        if ((F(S32, e, 0) & lbl_803C5D5C[0].mask) == lbl_803C5D5C[0].val) continue;
        L->Add(e);
        if ((F(S32, e, 0) & lbl_803C5D1C[0].mask) == lbl_803C5D1C[0].val) {
            switch (F(S32, e, 0x1fc)) {
            case 0x27: F(S32, p, 0x6390) |= 1; break;
            case 7: F(S32, p, 0x6390) |= 2; break;
            case 0xba: F(S32, p, 0x6390) |= 4; break;
            }
        }
    }
}
