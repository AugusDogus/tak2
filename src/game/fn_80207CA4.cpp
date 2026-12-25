#include "port/types.h"
struct V3 { S32 x, y, z; };
struct S { S32 a, b, c; GP(V3) v0c; GP(V3) v10; S32 f14; GP(V3) v18; };
extern "C" void Simple__GetWeaponHitInfo(S* s, S32* a, S32* b, S32* c, V3* d, V3* g, V3* e, S32* f) {
    V3* e2 = e;
    if (a) *a = s->a;
    if (b) *b = s->b;
    if (c) *c = s->c;
    if (f) *f = s->f14;
    if (d) *d = *s->v0c;
    if (e2) *e2 = *s->v10;
    if (g) *g = *s->v18;
}
