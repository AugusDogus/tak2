#include "port/types.h"
extern "C" { void SceneMgr__DetachInstance(void* p, int a); int fn_801BDA3C(void* p); }
struct N { S32 free0; char pad[0xf0]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 pad; S32 count; };
struct O { char pad[0x34]; L l; char pad2[0x44 - 0x34 - 16]; GP(N) pfree; };
extern "C" void GroundDecalSet__ReleaseDecal(O* o, N* n) {
    if (n) {
        SceneMgr__DetachInstance(n, 0);
        fn_801BDA3C(n);
        L* l = &o->l;
        if (l->head == n) l->head = n->next;
        else n->prev->next = n->next;
        if (l->tail == n) l->tail = n->prev;
        else n->next->prev = n->prev;
        n->prev = 0;
        n->next = 0;
        l->count = l->count - 1;
        if (n) {
            n->free0 = (int)o->pfree;
            o->pfree = n;
        }
    }
}
