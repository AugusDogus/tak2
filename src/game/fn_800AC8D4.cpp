// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x414=1
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x414=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x414=1 PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x414=1,a1+0x44c=0x47c35000 PPC_VRET=0x92300000
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x414=0
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_POKE=a1+0x414=2
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
// Collision shape of an object: local box, rotation, centre; entity with the body (virtual Get, slot 14) at +0x190.
struct Shape {
    S32 kind;
    Vec3f lo, hi;            // +4, +0x10
    F32 radius;
    GP(Mtx33) rot;           // +0x20
    GP(Vec3f) pos;           // +0x24
};
struct Body { VS8(a) VS6(b) virtual Shape* GetShape(); };   // slot 14
// Overlap query of two oriented boxes on the stack (kind 3, vtable lbl_803736A8, test fn_8022961C).
struct Pair;
extern "C" {
extern char lbl_803736A8[];              // vtable of the box pair query
extern char lbl_80344EA0[];              // vtable of pooled objects
int fn_8022961C(Pair*);                  // box against box
}
struct Pooled {
    GP(void) pool;
    S32 link[3];
    GP(char) vt;
    Pooled(void* p) { pool = p; }
    ~Pooled() { vt = lbl_80344EA0; }
};
struct Pair : Pooled {
    S32 kind;
    GP(Shape) a;
    GP(Shape) b;
    Pair(void* p, int k, Shape* x, Shape* y) : Pooled(p) { kind = k; vt = lbl_803736A8; a = x; b = y; }
};
struct Pair3 : Pair {
    U32 flags;
    S32 hit;
    Vec3f pts[48];
    char pad268[0x3e0 - 0x268];
    Pair3(Shape* x, Shape* y) : Pair(0, 3, x, y) { flags = 0; }
    int Test() { return fn_8022961C(this); }
};
struct Entity { char p0[0x190]; };
struct Vent : Entity, Body {
    char p194[0x414 - 0x194];
    S32 mode;
    char p418[0x44c - 0x418];
    F32 range;
    float Bottom() { float y = GetShape()->pos->y; return y + GetShape()->lo.y; }
};
static inline float LenSqXZ(const Vec3f& d) { return d.x * d.x + d.z * d.z; }
// Whether object `b` is in reach of `a`. In mode +0x414 == 1: b's height must lie between a's height + its shape's
// +8 and a's height + its shape's +0x14 + 1, and the horizontal distance squared within +0x44c. Otherwise a shape
// pair query (kind 3) on the two bodies decides.
extern "C" int fn_800AC8D4(Vent* a, Vent* b)
{
    if (a->mode == 1) {
        float lo = a->Bottom();
        float hi = a->GetShape()->pos->y;
        hi += a->GetShape()->hi.y;
        hi += 1.0f;
        if (b->GetShape()->pos->y < lo || !(b->GetShape()->pos->y <= hi)) return 0;
        Vec3f d = *b->GetShape()->pos - *a->GetShape()->pos;
        return LenSqXZ(d) <= a->range;
    }
    Shape* sa = a->GetShape();
    Pair3 q(sa, b->GetShape());
    Pair3* p = &q;
    return p->Test();
}
