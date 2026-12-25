#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801150AC=1,fn_802AFEBC=8 PPC_POKE=0x92500000=0x92600000,0x92502958=0,0x92600080=0x92700000,0x92700114=0x92800000,0x927000f0=0x92900000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801150AC=6,fn_802AFEBC=8 PPC_POKE=0x92500000=0x92600000,0x92502958=0,0x92600080=0x92700000,0x92700114=0x92800000,0x927000f0=0x92900000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801150AC=7,fn_802AFEBC=7 PPC_POKE=0x92500000=0x92600000,0x92502958=0,0x92600080=0x92700000,0x92700114=0x92800000,0x927000f0=0x92900000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801150AC=2,fn_802AFEBC=3 PPC_POKE=0x92500000=0x92600000,0x92502958=0,0x92600080=0x92700000,0x92700114=0x92800000,0x927000f0=0x92900000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_801150AC=1 PPC_POKE=0x92500000=0x92600000,0x92502958=1,0x92600080=0x92700000,0x92700114=0x92800000,0x927000f0=0x92900000
struct Flags { char p[0x14]; S32 on; };
struct Model { char pad[0xf0]; GP(Flags) f; char pf4[0x20]; GP(char) anim; };
struct Pl { char pad[0x80]; GP(Model) m; };
struct P { GP(Pl) pl; char p4[0x2954]; S32 mask; };
extern "C" int fn_801150AC(Pl*, int);
extern "C" int fn_802AFEBC(char*);
extern "C" void fn_80139098(P* p)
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
