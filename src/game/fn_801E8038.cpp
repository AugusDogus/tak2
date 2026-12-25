// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=1
// ppcdiff-run: PPC_ARGS=a2=2
#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct Seg { char p0[0x50]; Vec3f pos; };              // 0x5c bytes
struct SegList { Seg& At(unsigned i) { return items[i]; } char p0[8]; GP(Seg) items; U32 count; };
struct Model { char p0[0x104]; U32 flags; };
struct Obj;
struct Base {
    U32 type;
    char p4[0xc];
    S32 flags10;
    char p14[0x1c];
    VS8(a) VS8(b) VS8(c) VS5(d) virtual int Query(Obj* who); VS6(e) virtual SegList* Segs();   // slots 29 and 36
    int Has(const S32& f) { return (flags10 & f) != 0; }
};
struct Obj : Base {
    Vec3f pos;
    char p40[0x80 - 0x40];
    GP(Model) model;
    char p84[0x128 - 0x84];
    S32 mask;
    char p12c[0x27c - 0x12c];
    Vec3f center;
    char p288[0x4b0 - 0x288];
    S32 f4b0;
    char p4b4[0x4fc - 0x4b4];
    S32 f4fc, f500;
    char p504[4];
    S32 f508, f50c, f510, f514;
    char p518[0x5c8 - 0x518];
    S32 f5c8;
};
struct Contact { char p0[0x18]; GP(Obj) first; };
extern "C" {
extern TypeId lbl_803C5CFC[];
extern TypeId lbl_803C5D4C[];
extern const S32 lbl_80407070, lbl_80407084, lbl_8040706C, lbl_80407088;
extern S32 lbl_80405BD4;
extern char lbl_803D6148[];
int fn_802C16D0(Contact*, void*, Vec3f*, Vec3f*);
int fn_802C1648(Contact*, Vec3f*, Vec3f*);
void fn_802C217C(Contact*, Vec3f*, Vec3f*, F32*, F32*);
int fn_801E7370(Obj*, Vec3f*, Vec3f*);
}
static inline void Flip(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
static inline int IsType(Obj* o, TypeId* t) { return (o->type & t->mask) == t->value; }
// Resolves the contact between o and other: when o must yield (push), moves its position, centre and segments out by the overlap
// and passes the hit on to fn_801E7370. Returns the result flags.
extern "C" int fn_801E8038(Obj* o, Obj* other, Contact* ctx)
{
    int push = 1;
    int hit = 0;
    int isActor = 0;
    int res = lbl_80407084;
    o->f5c8 = lbl_80407070;
    if (IsType(other, lbl_803C5CFC)) {
        isActor = 1;
        if (o->f4fc == 0) push = 0;
        else if (o->mask & lbl_80407070) push = 0;
        else if (other->Query(o) & lbl_8040706C) push = 0;
        else if (other->Has(lbl_80405BD4) && o->f510 == 0) push = 0;
        else if (IsType(other, lbl_803C5D4C) && other->f500 == 0) push = 0;
        if (other->mask & lbl_80407070) push = 1;
        if (IsType(other, lbl_803C5CFC)) o->f5c8 = other->mask;
        if (IsType(other, lbl_803C5D4C) && other->f5c8 == lbl_80407070) o->f5c8 = other->f5c8;
    }
    if (o->f4b0 || o->f514) push = 0;
    Vec3f P;
    Vec3f N;
    F32 d1;
    F32 d2;
    int h;
    if (o->f508) h = fn_802C16D0(ctx, lbl_803D6148, &P, &N);
    else h = fn_802C1648(ctx, &P, &N);
    if (h) {
        fn_802C217C(ctx, &P, &N, &d1, &d2);
        if (ctx->first == o) Flip(N);
        hit = 1;
    }
    if (push && hit) {
        Vec3f d = N * (d1 + d2 + 0.04f);
        o->pos += d;
        o->center += d;
        res |= lbl_80407088;
        SegList* l = o->Segs();
        if (l) {
            for (unsigned i = 0; i < l->count; i++) { Seg* e = &l->items[i]; e->pos += d; }
        }
        if (isActor && d.y > 0.0f) {
            o->f500 = 0;
            o->model->flags &= ~0x10000000;
        }
    }
    if (push && hit) res |= fn_801E7370(o, &P, &N);
    return res;
}
