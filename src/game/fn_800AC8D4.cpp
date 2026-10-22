// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x414=1
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x414=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x414=1 PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x414=1,a1+0x44c=0x47c35000 PPC_VRET=0x92300000
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x414=0
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_POKE=a1+0x414=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803736A8[];              // vtable of the pair query
extern char lbl_80344EA0[];              // vtable of its base
int fn_8022961C(void* q);                // in a1=9   run a shape-pair query
}
struct Body { VS8(a) VS6(b) virtual char* Shape(); };
struct Query {
    S32 hits;
    S32 pad[3];
    GP(char) vt;
    S32 kind;
    GP(char) a;
    GP(char) b;
    S32 n;
    char rest[0x3bc];
};
static inline char* Shape(char* o) { return ((Body*)(o + 0x190))->Shape(); }
// Whether object `b` is in reach of `a`. In mode +0x414 == 1: b's height must lie between a's height + its shape's
// +8 and a's height + its shape's +0x14 + 1, and the horizontal distance squared within +0x44c. Otherwise a shape
// pair query (kind 3) on the two bodies decides.
extern "C" int fn_800AC8D4(char* a, char* b)
{
    if (F(S32, a, 0x414) == 1) {
        float lo = F(F32, F(GP(char), Shape(a), 0x24), 4);
        lo = lo + F(F32, Shape(a), 8);
        float hi = F(F32, F(GP(char), Shape(a), 0x24), 4);
        hi = hi + F(F32, Shape(a), 0x14);
        hi = hi + 1.0f;
        if (OLt(F(F32, F(GP(char), Shape(b), 0x24), 4), lo)) return 0;
        if (!OLe(F(F32, F(GP(char), Shape(b), 0x24), 4), hi)) return 0;
        char* pb = F(GP(char), Shape(b), 0x24);
        char* pa = F(GP(char), Shape(a), 0x24);
        float dz = F(F32, pb, 8) - F(F32, pa, 8);
        float dx = F(F32, pb, 0) - F(F32, pa, 0);
        return OLe(dx * dx + dz * dz, F(F32, a, 0x44c)) ? 1 : 0;
    }
    Query q;
    char* ta = Shape(a);
    char* tb = Shape(b);
    q.hits = 0;
    q.kind = 3;
    q.vt = lbl_803736A8;
    q.a = ta;
    q.b = tb;
    q.n = 0;
    int r = fn_8022961C(&q);
    q.vt = lbl_80344EA0;
    return r;
}
