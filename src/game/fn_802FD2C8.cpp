#include "port/types.h"
extern "C" { void fn_802DCB94(int g, char* src, int a, int b, int c); extern S32 lbl_80405948; extern const F32 lbl_8038A870[]; extern const F32 lbl_8038A874[]; }
struct V3 { S32 x, y, z; };
struct S { char pad0[4]; F32 w, h; char pad1[0x404]; V3 v; F32 f; };
struct O { char pad[0x14c]; F32 k1, k2; char pad2[8]; F32 w, h, iw, ih; V3 v; F32 f; };
extern "C" int fn_802FD2C8(O* o, int unused, S* s, int a, int b, int c) {
    V3* sv = &s->v;
    V3* dv = &o->v;
    float t2 = s->w;
    o->w = t2;
    float t1 = s->h;
    o->iw = lbl_8038A870[0] / t2; o->h = t1;
    o->ih = lbl_8038A870[0] / t1;
    *dv = *sv;
    float t2b = lbl_8038A874[0];
    o->k1 = t2b; float t2c = lbl_8038A874[0]; o->k2 = t2c; 
    
    o->f = s->f;
    fn_802DCB94(lbl_80405948, (char*)s, a, b, c);
    return 1;
}
