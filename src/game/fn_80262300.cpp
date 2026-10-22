#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80405794=0x92000000,0x92000384=0x92100000,0x921001c0=0x92200000,0x922001b0=0,0x922001b4=0x10000000,0x92200144=1,0x921001b0=0x2000,0x92100144=1,0x92100098=0x100,0x921001b4=5
// ppcdiff-run: PPC_POKE=0x80405794=0x92000000,0x92000384=0x92100000,0x921001c0=0x92200000,0x922001b0=0,0x922001b4=0x10000000,0x92200144=1,0x921001b0=0x800,0x92100128=0x600,0x921000b4=1,0x921001b4=5
// ppcdiff-run: PPC_POKE=0x80405794=0x92000000,0x92000384=0x92100000,0x921001c0=0x92200000,0x922001b0=0,0x922001b4=0x10000000,0x92200144=1,0x921001b0=0x800,0x92100128=0x1000,0x921001b4=5
// ppcdiff-run: PPC_POKE=0x80405794=0x92000000,0x92000384=0x92100000,0x921001c0=0x92200000,0x922001b0=0,0x922001b4=0x10000000,0x92200144=1,0x921001b0=0x2000,0x92100144=0,0x92100098=0x100
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80405794;
int OSEnableInterrupts(void);
void OSRestoreInterrupts(int);
void fn_80314B58(void);
void fn_80263A00(void*);
}
extern "C" void fn_80262300(void)
{
    int ie = OSEnableInterrupts();
    fn_80314B58();
    char* g = lbl_80405794;
    if (g) {
        char* s = F(char*, g, 0x384);
        if (s) {
            char* p = F(char*, s, 0x1c0);
            unsigned v = F(unsigned, p, 0x1b2);
            int st = 0;
            if (p)
                st = F(unsigned short, p, 0x146);
            if (st == 1) {
                unsigned old = F(unsigned, s, 0x1b0);
                if (v < old) {
                    if (F(int, s, 0x144))
                        F(int, s, 0x1d0) = 0;
                    fn_80263A00(s + 0xc0);
                } else {
                    unsigned lim = F(unsigned, s, 0x128) * 2;
                    if (!(v < lim) && old < lim) {
                        if (F(int, s, 0xb4))
                            F(int, s, 0x1d0) = 0;
                        fn_80263A00(s + 0x30);
                    }
                }
                unsigned o2 = F(unsigned, s, 0x1b0);
                unsigned add;
                if (v < o2)
                    add = v - F(unsigned, s, 0x98) + 0x8000 - o2;
                else
                    add = v - o2;
                F(unsigned, s, 0x1b4) = F(unsigned, s, 0x1b4) + add;
            }
            F(unsigned, s, 0x1b0) = v;
        }
    }
    OSRestoreInterrupts(ie);
}
