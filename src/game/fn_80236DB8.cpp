#include "port/types.h"
#include "math/vec.h"
struct T24 { unsigned char b0, b1, b2; int Get() const { return b0 | (b1 << 8) | (b2 << 16); } };
struct T { char pad[0x14]; S32 i14, i18; T24 i1c; unsigned char set; };
struct E { GP(T) t; char pad[0xc]; Vec3f v10, v1c, v28; S32 i34, i38, i3c; char pad2[0x4c - 0x40]; };
struct M { char pad[0x18]; S32 n; char pad2[4]; GP(E) e; };
struct Q { char pad[0x18]; S32 n; };
struct O { char pad[0xc]; GP(M) m; GP(Q) q; };
extern "C" GP(Vec3f) lbl_803A81F4[];
extern "C" int fn_80236EDC(O*, Vec3f*, Vec3f*);
extern "C" int fn_80236DB8(O* o)
{
    if (!o->q) return 0;
    if (o->q->n <= 0) {
        for (int i = 0, n = o->m->n; i < n; i++) {
            E* e = &o->m->e[i];
            e->i34 = fn_80236EDC(o, &lbl_803A81F4[e->t->set][e->t->i14], &e->v10);
            e->i38 = fn_80236EDC(o, &lbl_803A81F4[e->t->set][e->t->i18], &e->v1c);
            e->i3c = fn_80236EDC(o, &lbl_803A81F4[e->t->set][e->t->i1c.Get()], &e->v28);
        }
    }
    return 1;
}
