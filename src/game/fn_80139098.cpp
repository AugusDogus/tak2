#include "port/types.h"
struct Flags { char p[0x14]; S32 on; };
struct Model { char pad[0xf0]; GP(Flags) f; char pf4[0x20]; GP(char) anim; };
struct Pl { char pad[0x80]; GP(Model) m; };
struct P { GP(Pl) pl; char p4[0x2954]; S32 mask; };
extern "C" int fn_801150AC(Pl*, int);
extern "C" int fn_802AFEBC(char*);
extern "C" void TestFootprint(P* p)
{
    int a = fn_801150AC(p->pl, 0);
    int b = fn_801150AC(p->pl, 0);
    int c = fn_801150AC(p->pl, 0);
    Model* m = p->pl->m;
    if (!m->anim || (p->mask & a)) {
        m->f->on = 0;
        return;
    }
    int n = fn_802AFEBC(m->anim);
    int e = (b + 3) % n;
    if (e < b ? ((c >= 0 && c < e) || (c >= b && c < n)) : (c >= b && c < e)) {
        p->mask = a;
        p->pl->m->f->on = 1;
    } else {
        p->pl->m->f->on = 0;
    }
}
