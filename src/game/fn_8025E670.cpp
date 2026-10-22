// ppcdiff-plain: off memcpy is stubbed, so the header counts come from random memory (loops past the step limit with --sane); the steered header below has 2 A records, 1 B record with 2 pointers
// ppcdiff-run: PPC_POKE=0x9300400c=2,0x93004010=1,0x93004014=0x10,0x93004018=0xE7,0x9300401c=0x1E3,0x93004100=0x10,0x93004104=0,0x93004114=0,0x93004118=0x20,0x93004200=0x10,0x93004210=0x2EF,0x93004208=2,0x93004500=4,0x93004504=0
// ppcdiff-run: PPC_POKE=0x9300400c=2,0x93004010=2,0x93004014=0x10,0x93004018=0xE7,0x9300401c=0x1E3,0x93004100=0x10,0x93004104=0,0x93004114=0,0x93004118=0x20,0x93004200=0x10,0x93004210=0x2EF,0x93004208=2,0x93004500=4,0x93004504=0,0x93004214=0x20,0x93004224=0x40,0x9300421c=1,0x93004264=7
// ppcdiff-run: PPC_POKE=0x9300400c=2,0x93004010=1,0x93004014=0x10,0x93004018=0xE7,0x9300401c=0x1E3,0x93004100=0x10,0x93004104=0,0x93004114=0,0x93004118=0x20,0x93004200=0x10,0x93004210=0x2EF,0x93004208=2,0x93004500=4,0x93004504=0,0x93004014=0,0x93004018=0,0x9300401c=0,0x9300400c=0,0x93004010=0
// ppcdiff-run: PPC_RET=fn_801BB95C=0 PPC_POKE=a1+8=0
// ppcdiff-run: PPC_POKE=0x9300400c=2,0x93004010=1,0x93004014=0x10,0x93004018=0xE7,0x9300401c=0x1E3,0x93004100=0x10,0x93004104=0,0x93004114=0,0x93004118=0x20,0x93004200=0x10,0x93004210=0x2EF,0x93004208=2,0x93004500=4,0x93004504=0,0x93004200=0,0x93004210=0,0x93004208=0
#include "port/types.h"
// PORT NOTE: the header holds self-relative offsets that are turned into guest addresses in place; reading them back as pointers
// ((char*)o->h->o18) needs a guest-address -> host-pointer conversion on the host build (no macro for it in port/types.h yet)
extern "C" {
void* memcpy(void*, const void*, ...);
void fn_801BBA44(void*);
void* fn_801BB95C(int);
}
struct H { char pad[0xc]; S32 nA; S32 nB; S32 o14; S32 o18; S32 o1c; };
struct O { char pad[8]; GP(H) h; };
#define W(p, off) PORT_F(S32, p, off)
extern "C" int fn_8025E670(O* o, const void* src, int size)
{
    if (o->h) delete[] (char*)o->h;
    o->h = (H*)new char[size];
    if (!o->h) return 0;
    memcpy(o->h, src, size);
    if (o->h->o14) o->h->o14 += (int)PORT_ADDR((H*)o->h) + 0x15;
    if (o->h->o18) o->h->o18 += (int)PORT_ADDR((H*)o->h) + 0x19;
    if (o->h->o1c) o->h->o1c += (int)PORT_ADDR((H*)o->h) + 0x1d;
    for (int i = 0; i < o->h->nA; i++) {
        char* a = (char*)o->h->o18 + i * 0x14;
        if (W(a, 0)) W(a, 0) += (int)PORT_ADDR(a) + 1;
        a = (char*)o->h->o18 + i * 0x14;
        if (W(a, 4)) W(a, 4) += (int)PORT_ADDR(a) + 5;
    }
    for (int i = 0; i < o->h->nB; i++) {
        char* b = (char*)o->h->o1c + i * 0x14;
        if (W(b, 0)) W(b, 0) += (int)PORT_ADDR(b) + 1;
        b = (char*)o->h->o1c + i * 0x14;
        if (W(b, 0x10)) W(b, 0x10) += (int)PORT_ADDR(b) + 0x11;
        b = (char*)o->h->o1c + i * 0x14;
        for (int j = 0; j < W(b, 8); j++) {
            char* p = (char*)W(b, 0x10) + j * 4;
            if (W(p, 0)) W(p, 0) += (int)PORT_ADDR(p) + 1;
            b = (char*)o->h->o1c + i * 0x14;
        }
    }
    return 1;
}
