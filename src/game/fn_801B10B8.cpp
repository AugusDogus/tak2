// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=1
// ppcdiff-run: PPC_ARGS=a2=2
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct TypeId { U32 value, mask; };
// Surface material selector with a history of the last 64 pushed ids
struct Selector {
    VS8(a) VS4(b)
    virtual int Resolve();     // V12
    virtual void Apply(int);   // V13
};
struct Selection : public Selector {
    S32 dflt;     // 0x04
    S32 cur;      // 0x08
    S32 x0c;
    S32 head;     // 0x10
    S32 count;    // 0x14
    S32 wrapped;  // 0x18
    S32 ids[64];  // 0x1c
    void Advance()
    {
        if (head <= 0x7ffffffe) head = head + 1;
        else { head = 0; wrapped = 0; }
        if (count <= 0x7ffffffe) count = count + 1;
        else { count = 0; wrapped = 1; }
        cur = head;
    }
    void Push(int id)
    {
        Advance();
        if (id >= 0) ids[cur & 63] = id;
        else ids[cur & 63] = dflt;
        Apply(Resolve());
    }
};
struct Tri { U8 pad00[6]; U8 material; };
struct TriList {
    U8 pad00[0x18]; S32 count; U8 pad1c[4]; GP(GP(Tri)) tris;
};
struct Cell { U8 pad00[0x5a]; U8 material; };
struct Shape { U8 pad00[0x14]; S32 kind; U8 pad18[4]; GP(Cell) cell; U8 pad20[0x14]; GP(TriList) list;
    Tri* Get(int i) { if (!list || i >= list->count) return 0; return list->tris[i]; }
};
struct Owner { U8 pad00[0x1c]; GP(Shape) shape; };
struct Base {
    U8 pad00[0x30];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS6(f)
    virtual void V46(const Vec3f& v);
    virtual void V47();
};
struct Sub { S32 x; };
struct Body : public Base {
    U8 pad34[0x15c];
    Sub sub; // 0x190
};
struct ObjBase {
    U32 type;
    U8 pad04[0x2c];
    VS8(a) VS8(b) VS8(c) VS5(d)
    virtual int V29(Body*);
};
struct Obj : public ObjBase { U8 pad34[0x64]; GP(void) surface; };
struct Contact { U8 pad00[0x18]; GP(Body) b; GP(Owner) owner; };
extern "C" {
extern TypeId lbl_803C5CFC[];
extern TypeId lbl_803C5C6C[];
extern S32 lbl_8040706C;
extern S32 lbl_80407070;
extern S32 lbl_80407084;
extern S32 lbl_80407088;
extern GP(Selection) lbl_80405774;
int fn_802C1648(Contact*, Vec3f*, Vec3f*);
void fn_802C217C(Contact*, Vec3f*, Vec3f*, F32*, F32*);
void fn_801B30B4(Sub*, void*, Vec3f*, Vec3f*);
}
// The one-pass loop decides register allocation in the caller; a plain return does not match.
static inline int IsType(Obj* o, U32 value, U32 mask)
{
    do {
        return (o->type & mask) == value;
    } while (0);
}
static inline void Flip(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
// Contact of body a with the object m: push a out of it and resolve the contact against m's surface.
extern "C" int fn_801B10B8(Body* a, Obj* m, Contact* c)
{
    void* surface;
    if ((m->type & lbl_803C5CFC[0].mask) == lbl_803C5CFC[0].value) {
        int fl = m->V29(a);
        if (fl & lbl_8040706C) return lbl_80407084;
        if (!(fl & lbl_80407070)) return lbl_80407084;
        surface = m->surface;
    } else {
        surface = lbl_80405774;
        Shape* s = c->owner->shape;
        if (s->kind == 2) {
            Tri* t = s->Get(0);
            if (t) lbl_80405774->Push(t->material);
        } else if (s->kind == 3) {
            if (IsType(m, lbl_803C5C6C[0].value, lbl_803C5C6C[0].mask)) lbl_80405774->Push(s->cell->material);
        }
    }
    Vec3f p;
    Vec3f n;
    if (!fn_802C1648(c, &p, &n)) return lbl_80407084;
    float da;
    float db;
    fn_802C217C(c, &p, &n, &da, &db);
    da += db;
    if (a == c->b) Flip(n);
    a->V46(n * da);
    a->V47();
    fn_801B30B4(&a->sub, surface, &p, &n);
    return lbl_80407088;
}
