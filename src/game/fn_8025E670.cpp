#include "port/types.h"
// PORT NOTE: the header holds self-relative offsets that are turned into guest addresses in place.
extern "C" {
void* memcpy(void*, const void*, unsigned int);
void Heap_DeleteArray(void*);
void* Heap_NewArray(int);
}
struct A { S32 a, b; char pad[0xc]; };
struct B { S32 a; char pad[4]; S32 n; char pad2[4]; S32 list; };
struct H { char pad[0xc]; S32 nA; S32 nB; S32 o14; S32 as; S32 bs; };
struct O { char pad[8]; GP(H) h; };
// The file stores offset - 1 relative to the field itself; 0 is null.
#define FIX(x) if (x) (x) = (x) + (int)PORT_ADDR(&(x)) + 1
#define AS PORT_PTR(A, o->h->as)
#define BS PORT_PTR(B, o->h->bs)
extern "C" int fn_8025E670(O* o, const void* src, int size)
{
    int i, j;
    if (o->h) Heap_DeleteArray(o->h);
    o->h = (H*)Heap_NewArray(size);
    if (!o->h) return 0;
    memcpy(o->h, src, size);
    FIX(o->h->o14);
    FIX(o->h->as);
    FIX(o->h->bs);
    for (i = 0; i < o->h->nA; i++) {
        FIX(AS[i].a);
        FIX(AS[i].b);
    }
    for (i = 0; i < o->h->nB; i++) {
        FIX(BS[i].a);
        FIX(BS[i].list);
        for (j = 0; j < BS[i].n; j++) {
            FIX(PORT_PTR(S32, BS[i].list)[j]);
        }
    }
    return 1;
}
