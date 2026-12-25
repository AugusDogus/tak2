// ppcdiff-plain: off memcpy is stubbed, so the header counts come from random memory (loops past the step limit with --sane); the steered header below has 2 A records, 1 B record with 2 pointers
// ppcdiff-run: PPC_POKE=0x9300400c=2,0x93004010=1,0x93004014=0x10,0x93004018=0xE7,0x9300401c=0x1E3,0x93004100=0x10,0x93004104=0,0x93004114=0,0x93004118=0x20,0x93004200=0x10,0x93004210=0x2EF,0x93004208=2,0x93004500=4,0x93004504=0
// ppcdiff-run: PPC_POKE=0x9300400c=2,0x93004010=2,0x93004014=0x10,0x93004018=0xE7,0x9300401c=0x1E3,0x93004100=0x10,0x93004104=0,0x93004114=0,0x93004118=0x20,0x93004200=0x10,0x93004210=0x2EF,0x93004208=2,0x93004500=4,0x93004504=0,0x93004214=0x20,0x93004224=0x40,0x9300421c=1,0x93004264=7
// ppcdiff-run: PPC_POKE=0x9300400c=2,0x93004010=1,0x93004014=0x10,0x93004018=0xE7,0x9300401c=0x1E3,0x93004100=0x10,0x93004104=0,0x93004114=0,0x93004118=0x20,0x93004200=0x10,0x93004210=0x2EF,0x93004208=2,0x93004500=4,0x93004504=0,0x93004014=0,0x93004018=0,0x9300401c=0,0x9300400c=0,0x93004010=0
// ppcdiff-run: PPC_RET=fn_801BB95C=0 PPC_POKE=a1+8=0
// ppcdiff-run: PPC_POKE=0x9300400c=2,0x93004010=1,0x93004014=0x10,0x93004018=0xE7,0x9300401c=0x1E3,0x93004100=0x10,0x93004104=0,0x93004114=0,0x93004118=0x20,0x93004200=0x10,0x93004210=0x2EF,0x93004208=2,0x93004500=4,0x93004504=0,0x93004200=0,0x93004210=0,0x93004208=0
#include "port/types.h"
// PORT NOTE: the header holds self-relative offsets that are turned into guest addresses in place.
extern "C" {
void* memcpy(void*, const void*, unsigned int);
void fn_801BBA44(void*);
void* fn_801BB95C(int);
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
    if (o->h) fn_801BBA44(o->h);
    o->h = (H*)fn_801BB95C(size);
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
