#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
#include "game/vtab.h"
struct TypeId { U32 value, mask; };
struct Sub { S32 x; };
struct Base {
    U8 pad00[0x30];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS6(f)
    virtual void V46(const Vec3f& v);
    virtual void V47();
};
struct Body : public Base {
    U8 pad34[0x15c];
    Sub sub; // 0x190
};
struct Contact { U8 pad00[0x14]; GP(Body) a; GP(Body) b; };
extern "C" {
extern TypeId lbl_803C5D0C[];
extern S32 lbl_80407084;
extern S32 lbl_80407088;
int fn_802C1648(Contact*, Vec3f*, Vec3f*);
void fn_802C217C(Contact*, Vec3f*, Vec3f*, F32*, F32*);
void fn_801B3174(Sub*, Sub*, Vec3f*, Vec3f*);
}
// Contact message: push the two bodies apart along the normal n, then resolve the contact at p.
extern "C" int fn_801B0F2C(void* self, U32* msg, Contact* c, S32* r1, S32* r2)
{
    if ((*msg & lbl_803C5D0C[0].mask) != lbl_803C5D0C[0].value) return 0;
    Vec3f p;
    Vec3f n;
    if (!fn_802C1648(c, &p, &n)) {
        *r2 = *r1 = lbl_80407084;
        return 1;
    }
    float da;
    float db;
    fn_802C217C(c, &p, &n, &da, &db);
    Body* a = c->a;
    Body* b = c->b;
    a->V46(n * da);
    b->V46(n * -db);
    a->V47();
    b->V47();
    fn_801B3174(&a->sub, b ? &b->sub : 0, &p, &n);
    *r2 = *r1 = lbl_80407088;
    return 1;
}
