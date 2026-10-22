#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a5=0
#include "game/vtab.h"
extern "C" void* __builtin_new(unsigned);
struct Arena { GP(char) base; S32 p4, p8; S32 used; S32 last; S32 size; };
struct Rec {
    GP(Arena) arena; S32 h4; S32 h8; S32 hc; GP(void) vt; S32 f14, f18, f1c, f20, f24, f28, f2c, f30;
};
struct B { char pad[0x30]; VS1(a) virtual void* S1(void*); virtual int S2(Rec*); };
struct Other { char pad[0x28]; GP(B) owner; S32 f2c; };
extern "C" {
extern char lbl_8037FE78[];
void fn_80220564(Rec*, void*, int, int, Arena*);
}
extern "C" int fn_802203CC(B* t, Other* o, int a, GP(Rec)* out, Arena* ar)
{
    if (t == o->owner)
        return 0;
    void* x = t->S1(o);
    if (!x)
        return 0;
    Rec* r;
    if (ar) {
        if (ar->used + 0x34 >= (unsigned)ar->size) {
            r = 0;
        } else {
            Rec* p = (Rec*)(ar->base + ar->used);
            p->h4 = ar->last;
            r = p;
            int u = ar->used;
            ar->last = u;
            ar->used = u + 0x34;
            p->h8 = u + 0x34;
            p->hc = ar->used;
        }
        if (r) {
            int z = 0;
            r->f30 = z;
            r->vt = lbl_8037FE78;
            r->arena = ar;
            r->f14 = z;
            r->f18 = z;
            r->f1c = z;
            r->f20 = z;
            r->f24 = z;
            r->f28 = z;
        }
    } else {
        r = (Rec*)__builtin_new(0x34);
        r->arena = ar;
        r->f14 = (int)ar;
        r->vt = lbl_8037FE78;
        r->f18 = (int)ar;
        r->f1c = (int)ar;
        r->f20 = (int)ar;
        r->f24 = (int)ar;
        r->f28 = (int)ar;
        r->f30 = (int)ar;
    }
    *out = r;
    if (r) {
        fn_80220564(r, x, o->f2c, a, ar);
        return t->S2(*out);
    }
    t->S2(0);
    return 0;
}
