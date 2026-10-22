#include "port/types.h"
extern "C" { void fn_801BBA44(void* p); void* memset(void*, int, unsigned int); }
struct E { char pad[0x4c]; GP(void) p4c; };
struct A { GP(E) data; S32 count; S32 cap; S32 grow; S32 clear; };
struct O { char pad[0xb4]; A a; };
extern "C" void fn_8025DEB8(O* o) {
    A* a = &o->a;
    int i = 0;
    if (i < a->count) {
        do {
            int ni = i + 1;
            int k = i;
            int c = a->count;
            while (k < 0) k += c;
            E* d = a->data;
            while (k >= c) k -= c;
            E* e = (E*)((char*)d + k * 0x50);
            if (e->p4c) fn_801BBA44(e->p4c);
            i = ni;
        } while (i < a->count);
    }
    if (o->a.clear) { if (o->a.data) memset(o->a.data, 0, o->a.cap * 0x50); }
    o->a.count = 0;
}
