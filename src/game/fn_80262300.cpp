// ppcdiff-run: PPC_POKE=0x80405794=0x92000000,0x92000384=0x92100000,0x921001c0=0x92200000,0x922001b0=0,0x922001b4=0x10000000,0x92200144=1,0x921001b0=0x2000,0x92100144=1,0x92100098=0x100,0x921001b4=5
// ppcdiff-run: PPC_POKE=0x80405794=0x92000000,0x92000384=0x92100000,0x921001c0=0x92200000,0x922001b0=0,0x922001b4=0x10000000,0x92200144=1,0x921001b0=0x800,0x92100128=0x600,0x921000b4=1,0x921001b4=5
// ppcdiff-run: PPC_POKE=0x80405794=0x92000000,0x92000384=0x92100000,0x921001c0=0x92200000,0x922001b0=0,0x922001b4=0x10000000,0x92200144=1,0x921001b0=0x800,0x92100128=0x1000,0x921001b4=5
// ppcdiff-run: PPC_POKE=0x80405794=0x92000000,0x92000384=0x92100000,0x921001c0=0x92200000,0x922001b0=0,0x922001b4=0x10000000,0x92200144=1,0x921001b0=0x2000,0x92100144=0,0x92100098=0x100
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int OSEnableInterrupts(void);
void OSRestoreInterrupts(int);
void fn_80314B58(void);
void fn_80263A00(void*);
extern GP(char) lbl_80405794;
}
extern "C" void fn_80262300(void) {
    int ie;
    char *s;
    char *obj;
    unsigned int pos;
    unsigned int cur;
    unsigned int cur2;
    unsigned int lim;
    int flag;
    int delta;
    int total;
    ie = OSEnableInterrupts();
    fn_80314B58();
    if (lbl_80405794 != 0) {
        s = *(GP(char)*)(lbl_80405794 + 900);
        if (s != 0) {
            obj = *(GP(char)*)(s + 448);
            flag = 0;
            pos = *(U32*)(obj + 434);
            if (obj != 0) {
                flag = *(U16*)(obj + 326);
            }
            if (flag == 1) {
                cur = *(U32*)(s + 432);
                if (pos < cur) {
                    if (*(S32*)(s + 324) != 0) {
                        *(S32*)(s + 464) = 0;
                    }
                    fn_80263A00(s + 192);
                } else {
                    lim = *(U32*)(s + 296) * 2;
                    if (pos >= lim && cur < lim) {
                        if (*(S32*)(s + 180) != 0) {
                            *(S32*)(s + 464) = 0;
                        }
                        fn_80263A00(s + 48);
                    }
                }
            }
            if (flag == 1) {
                cur2 = *(U32*)(s + 432);
                if (pos < cur2) {
                    delta = *(U32*)(s + 152);
                    total = *(S32*)(s + 436);
                    delta = pos - delta;
                    delta += 0x8000;
                    delta -= cur2;
                } else {
                    total = *(S32*)(s + 436);
                    delta = pos - cur2;
                }
                total += delta;
                *(S32*)(s + 436) = total;
            }
            *(U32*)(s + 432) = pos;
        }
    }
    OSRestoreInterrupts(ie);
}
