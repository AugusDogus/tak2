// ppcdiff-plain: off random walk counts (+0x88 index into a node chain, +0x90 entry count) run past the step limit; steered below
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x82000004=0x83000000,0x83000008=0x83000100,0x83000108=0x83000200,0x83000208=0,0x81000088=2,0x81000090=3,0x8100008c=-1,0x81000094=5,0x8100009c=6,0x810000a4=7
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x82000004=0x83000000,0x83000008=0x83000100,0x83000108=0x83000200,0x83000208=0,0x81000088=0,0x81000090=0,0x8100008c=4,0x81000084=0xff
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x82000004=0x83000000,0x83000008=0x83000100,0x83000108=0x83000200,0x83000208=0,0x81000088=1,0x81000090=1,0x8100008c=0,0x81000084=0 PPC_SEEDSTUB=1
#include "port/types.h"
extern "C" { void* fn_80275B34(void* y, int a); void* fn_8022944C(void* t, void* a, void* b, void* c); void* fn_801BB8D8(unsigned n); }
struct Nd { char pad[8]; GP(Nd) p8; };
struct X { char pad[4]; GP(Nd) p4; };
extern "C" int fn_80282F20(char* o, X* x, void* y) {
    unsigned c = *(U32*)(o + 0x88);
    unsigned i = 0;
    Nd* n = x->p4;
    while (i < c) { i++; n = n->p8; }
    unsigned k = *(U32*)(o + 0x90);
    *(GP(Nd)*)(o + 0x88) = n;
    char* a = o + 0x54; char* b = o + 0x78; char* d = o + 0x3c;
    i = 0;
    if (i < k) {
        char* p = o + 0x94;
        do {
            i++;
            *(GP(void)*)p = fn_80275B34(y, *(S32*)p);
            p += 8;
        } while (i < *(U32*)(o + 0x90));
    }
    *(GP(void)*)(o + 0x38) = fn_8022944C(fn_801BB8D8(0x28), a, b, d);
    unsigned f = *(U32*)(o + 0x84);
    if (*(S32*)(o + 0x8c) == -1) f |= 4; else f &= ~4u;
    *(U32*)(o + 0x84) = f;
    return 1;
}
