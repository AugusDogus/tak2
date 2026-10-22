#include "port/types.h"
#include "game/vtab.h"
struct D { char pad[0x58]; S32 f58, f5c, f60; };
struct Z { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) virtual void Set(void*); };
struct R { char pad[0x184]; GP(D) d; };
struct O {
    GP(Z) p0;
    char pad[0x1c - 4];
    S32 i1c;
    char pad2[0x54 - 0x20];
    GP(R) p54;
    GP(R) p58;
    GP(R) p5c;
};
extern "C" int fn_80246434(O* o, R* n) {
    if (n && n->d == 0) return 3;
    R* cur = o->p54;
    if (n == cur) return 1;
    if (cur) {
        R* pr = o->p58;
        if (pr) pr->d->f5c = (int)o->p5c;
        else cur->d->f60 = (int)o->p5c;
        if (o->p5c) o->p5c->d->f58 = (int)o->p58;
        o->p58 = 0;
        o->p5c = 0;
    }
    if (n) {
        o->p5c = (R*)n->d->f60;
        n->d->f60 = (int)o->p0;
        if (o->p5c) o->p5c->d->f58 = (int)o->p0;
    }
    if ((R*)o->i1c != o->p54) o->p0->Set(n);
    o->p54 = n;
    return 0;
}
