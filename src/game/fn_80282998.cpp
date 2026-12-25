#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0=0x15000000,a1+0x8c=1,a1+0x90=0x81000000
// ppcdiff-run: PPC_POKE=a1+0=0x15000000
// ppcdiff-run: PPC_POKE=a1+0=0x16000000
// ppcdiff-run: PPC_FEWVALS=2
struct O { unsigned char kind; char pad[0x8b]; S32 n; GP(char) base; };
extern "C" unsigned fn_80282998(O* o)
{
    char* q = o->base + o->n * 8;
    unsigned p = (unsigned)q;
    if (o->kind == 0x15) p = (p + 3) & ~3u;
    else p = (p + 0xf) & ~0xfu;
    return p;
}
