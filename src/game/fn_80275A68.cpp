#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0=0x03000100,a1+4=0x10000000,a1+8=0x20000000,a1+12=0x30000000
// ppcdiff-run: PPC_POKE=a1+0=0x03000200
// ppcdiff-run: PPC_POKE=a1+0=0x00000100
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
static inline unsigned short Sw16(unsigned short v) { return (v >> 8) | (v << 8); }
static inline unsigned Sw32(unsigned v) { return (v >> 24) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | (v << 24); }
extern "C" void fn_80275A68(U16* h) {
    unsigned short a = Sw16(h[0]);
    unsigned short b = Sw16(h[1]);
    h[0] = a;
    h[1] = b;
    if (b & 1) {
        h[1] = b | 4;
        unsigned short i = 0;
        U32* p = (U32*)h;
        while (i < a) {
            p[i + 1] = Sw32(p[i + 1]) + (unsigned)h;
            i++;
        }
    }
}
