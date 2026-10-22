#include "port/types.h"
struct V3 { F32 x, y, z; };
struct R { F32 f0; S32 i4, i8; V3 v; char pad[0x48 - 0x18]; V3 w; F32 f54; char pad2[0x6c - 0x58]; };
struct H1 { char pad[0xa0]; V3 va0; F32 fac; };
struct H2 { char pad[0x94]; V3 v94; };
struct Pn { char pad[0x34]; GP(struct Pm) p34; };
struct Pm { char pad[0xd8]; GP(H2) h; };
struct Pp { char pad[0xd8]; GP(H1) h; };
struct O { char pad[0xc]; GP(Pn) p0c; char pad2[0x3c - 0x10]; GP(R) r; };
extern "C" float lbl_803808D4[];
extern "C" float lbl_803808D8[];
extern "C" int fn_8023E8F4(O*, int, Pp*);
extern "C" int fn_80248E40(O* o, int i, Pp* p) {
    if (fn_8023E8F4(o, i, p)) {
        int off = i * 0x6c;
        H1* h = p->h;
        int z = 0;
        float k = lbl_803808D8[0];
        R* e = (R*)((char*)o->r + off);
        e->i4 = z;
        e = (R*)((char*)o->r + off);
        e->i8 = z;
        e = (R*)((char*)o->r + off);
        e->f0 = h->fac * h->fac;
        e = (R*)((char*)o->r + off);
        e->v = h->va0;
        float zf = lbl_803808D4[0];
        e = (R*)((char*)o->r + off);
        e->w.x = zf; e->w.z = zf; e->w.y = zf;
        e = (R*)((char*)o->r + off);
        e->f54 = k;
        if (i == 1) {
            o->r->i4 = z;
            o->r->i8 = z;
            H2* h2 = o->p0c->p34->h;
            o->r->v = h2->v94;
            o->r->w.x = zf; o->r->w.z = zf; o->r->w.y = zf;
            o->r->f54 = k;
        }
    }
    return 1;
}
