#include "port/types.h"
extern "C" void* memset(void*, int, unsigned int);
struct V { S32 x, y, z; };
struct S { S32 a, b; V v; F32 f14; char pad2[8]; F32 f20, f24; };
struct D { U32 fl; V v; F32 f10, f14, f18, f1c, f20; };
extern "C" void fn_802F8064(int u, S* s, D* d) {
    memset(d, 0, 0x34);
    if (s->a) d->fl = d->fl | 1;
    if (s->b) d->fl = d->fl | 4;
    else d->fl = d->fl | 2;
    V* sv = &s->v;
    int t = sv->x;
    V* dv = &d->v;
    dv->x = t;
    dv->z = sv->z;
    dv->y = sv->y;
    F32* p = (F32*)((char*)s + 0x14);
    d->f10 = s->f20;
    d->f14 = s->f24;
    d->f18 = s->f14;
    d->f1c = p[1];
    d->f20 = p[2];
}
