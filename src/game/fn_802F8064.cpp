#include "port/types.h"
extern "C" void* memset(void*, int, unsigned int);
struct V { S32 x, y, z; void Set(int ax, int ay, int az) { x = ax; y = ay; z = az; }
 V& operator=(const V& o) { Set(o.x, o.y, o.z); return *this; } };
struct VF { F32 x, y, z; };
struct S { S32 a, b; V v; VF f14; F32 f20, f24; };
struct D { U32 fl; V v; F32 f10, f14, f18, f1c, f20; };
extern "C" void fn_802F8064(int u, S* s, D* d) {
    memset(d, 0, 0x34);
    if (s->a) d->fl |= 1;
    if (s->b) d->fl |= 4;
    else d->fl |= 2;
    d->v = s->v;
    d->f10 = s->f20;
    d->f14 = s->f24;
    VF* p = &s->f14;
    d->f18 = p->x;
    d->f1c = p->y;
    d->f20 = p->z;
}
