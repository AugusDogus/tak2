#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
struct V3 { F32 x, y, z; };
struct E { char pad[8]; V3 a; V3 b; char pad2[0x5c - 0x20]; };
struct Tab { char pad[8]; GP(E) e; U32 n; };
struct O { char pad[0x160]; GP(Tab) t; GP(S32) ids; };
extern "C" {
int fn_8023B958(O*, int, unsigned char*);
int fn_8023B9D0(O*, int);
}
extern "C" int fn_80251C44(O* o, int a, V3* s)
{
    if (o->t == 0)
        return 0;
    unsigned char buf[8];
    if (fn_8023B958(o, a, buf) == 0)
        return 0;
    int id = fn_8023B9D0(o, buf[0]);
    unsigned j = 0;
    S32* p = o->ids;
    unsigned n = o->t->n;
    if (j < n && id != *p) {
        do {
            j++;
            if (!(j < n))
                break;
            p++;
        } while (id != *p);
    }
    if (j == o->t->n)
        return 0;
    E* e = &o->t->e[j];
    e->a.x = e->a.x * s->x;
    e->a.y = e->a.y * s->y;
    e->a.z = e->a.z * s->z;
    e->b.x = e->b.x * s->x;
    e->b.y = e->b.y * s->y;
    e->b.z = e->b.z * s->z;
    return 1;
}
