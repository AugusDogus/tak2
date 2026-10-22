#include "port/types.h"
#include "game/vtab.h"
struct OB { char d[0x30]; VS6(f0) virtual void s6(int a); };
struct Ob : OB { S32 pad34[0x8c - 0x34 + 0 >> 2]; S32 p8c; S32 p90; };
struct N { GP(Ob) obj; char pad[0x10]; GP(N) next; };
struct L { GP(N) head; };
extern "C" void fn_8023E3A4(L* l) {
    N* n = l->head;
    while (n) {
        Ob* o = n->obj;
        int f = 0;
        n = n->next;
        if (o->p8c) { if (!(o->p90 > 0)) f = 1; }
        if (f && o) o->s6(3);
    }
}
