#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
struct Trail {
    GP(Trail) prev;
    GP(Trail) next;
    U32 flags;
    S32 fc;
    S32 kind;
    S32 serial;
    GP(Vec3f) base;
    char pad1c[0x28 - 0x1c];
    F32 delay;
    F32 range;
    char pad30[0x3c - 0x30];
    GP(U32) h;
    GP(Vec3f) a;
    GP(Vec3f) b;
};
struct Cam { char pad[0x2c4]; Vec3f pos; };
struct List { GP(Trail) head; };
extern "C" {
extern GP(List) lbl_803D70A0[];
Cam* fn_8029AC10(int);
Cam* fn_8029AC60(Cam*, int);
void fn_802A2784(Trail*);
int fn_802A1F68(Trail*, float);
int fn_802A2520(Trail*, float);
}
extern "C" int fn_802A1D20(Trail* o, float dt)
{
    if (!(o->flags & 8)) return 1;
    if (o->delay > 0.0f) {
        o->delay -= dt;
        if (!(o->delay >= 0.0f)) return 0;
    }
    float best = 3.39e38f;
    for (Cam* p = fn_8029AC10(0); p; p = fn_8029AC60(p, 0)) {
        Vec3f d = p->pos - *o->base;
        float s = (d * d).Ref().Sum();
        if (!(s >= best)) best = s;
    }
    if (!(best <= o->range)) {
        fn_802A2784(o);
        return 1;
    }
    if (!o->h) {
        Trail* old = 0;
        for (Trail* n = lbl_803D70A0[0]->head; n; n = n->next) {
            if (n->kind == o->kind && n->h) {
                Trail* t = n;
                if (!(t->flags & 8)) {
                    old = t;
                    break;
                }
                if (t->flags & 0x10) {
                    if (!old || t->serial < old->serial) old = t;
                }
            }
        }
        if (!old) return 1;
        o->h = old->h;
        o->a = old->a;
        o->b = old->b;
        old->h = 0;
        old->a = 0;
        old->b = 0;
    }
    int mode = o->flags & 7;
    o->flags &= ~0x10;
    switch (mode) {
    case 0: return fn_802A1F68(o, dt);
    case 1: return fn_802A2520(o, dt);
    }
    return 1;
}
