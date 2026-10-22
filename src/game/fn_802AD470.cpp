#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=100000000.0 PPC_POKE=0x920000dc=0,0x920000d0=0x92100000,0x920000c8=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=3.0 PPC_POKE=0x920000dc=0x00800000,0x920000d0=0x92100000,0x920000c8=0x92200000
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern const F32 lbl_803842F0[]; void fn_802AD320(void* p); }
extern "C" void fn_802AD470(char* o, float f) {
    unsigned v = (unsigned)(f * lbl_803842F0[0]);
    if (v > 0xff) v = 0xff;
    if (o) {
        if (F(unsigned char, o, 0xdc) != v) {
            F(unsigned char, o, 0xdc) = v;
            unsigned w = F(unsigned, o, 0xdc);
            if (!(w & 0x800000)) {
                void* c = F(void*, o, 0xc8);
                F(unsigned, o, 0xdc) = w | 0x800000;
                if (c) fn_802AD320(c);
            }
            F(int, F(char*, o, 0xd0), 0x18) = 1;
        }
    }
}
