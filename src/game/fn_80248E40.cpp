#include "port/types.h"
struct V3 {
    F32 x, y, z;
    void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
struct R { F32 f0; S32 i4, i8; V3 v; char pad[0x48 - 0x18]; V3 w; F32 f54; char pad2[0x6c - 0x58]; };
struct Bone { char pad[0x94]; V3 v94; V3 va0; F32 fac; };
struct Pm { char pad[0xd8]; GP(Bone) h; };
struct Pn { char pad[0x34]; GP(Pm) p34; };
struct O { char pad[0xc]; GP(Pn) p0c; char pad2[0x3c - 0x10]; GP(R) r; };
extern "C" int fn_8023E8F4(O*, int, Pm*);
extern "C" int fn_80248E40(O* o, int i, Pm* p) {
    if (fn_8023E8F4(o, i, p)) {
        Bone* h = p->h;
        o->r[i].i4 = 0;
        o->r[i].i8 = 0;
        o->r[i].f0 = h->fac * h->fac;
        o->r[i].v = h->va0;
        o->r[i].w.Zero();
        o->r[i].f54 = 1.0f;
        if (i == 1) {
            o->r[0].i4 = 0;
            o->r[0].i8 = 0;
            o->r[0].v = o->p0c->p34->h->v94;
            o->r[0].w.Zero();
            o->r[0].f54 = 1.0f;
        }
    }
    return 1;
}
