#include "port/types.h"
#include "game/vtab.h"
struct E { char pad[0xc]; VS2(a) virtual void Del(int); };
struct L { GP(GP(E)) data; S32 n4, cap, ic; S32 i10; };
struct O { GP(L) p0; S32 i4; char pad[0x60 - 8]; GP(void) vp60; };
extern "C" char lbl_803828B0[];
extern "C" void* memset(void*, int, unsigned);
extern "C" void __builtin_delete(void*);
extern "C" void fn_8025EEB8(O* o, int a) {
    o->vp60 = lbl_803828B0;
    if (o->i4) {
        unsigned n = o->p0->n4;
        for (unsigned i = 0; i < n; i++) {
            L* l = o->p0;
            int k = i;
            int cnt = l->n4;
            while (k < 0) k += cnt;
            while (k >= cnt) k -= cnt;
            E* e = *(GP(E)*)((char*)(int)l->data + (k << 2));
            if (e) e->Del(3);
        }
    }
    L* l = o->p0;
    if (l->i10 && l->data) memset(l->data, 0, l->cap << 2);
    l->n4 = 0;
    L* l2 = o->p0;
    if (l2) {
        if (l2->data) __builtin_delete(l2->data);
        __builtin_delete(l2);
    }
    if (a & 1) __builtin_delete(o);
}
