// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
unsigned int fn_801BC6C4(void);
void fn_801BCEF0(int);
extern S32 lbl_803D49F4[];
extern S32 lbl_8040565C;
extern unsigned long long lbl_80405F48;
extern S32 lbl_80405F68;
extern S32 lbl_80405F6C;

void fn_801BCD70(int id) {
    if (lbl_8040565C != 0) {
        if (id != -1) {
            if (lbl_80405F68 != 0) {
                int off = id * 0x228;
                fn_801BC6C4();
                char* sec = PORT_PTR(char, off + lbl_8040565C);
                if (PORT_F(U32, sec, 0x1D8) == 1) {
                    PORT_F(unsigned long long, sec, 0x1D0) = lbl_80405F48;
                    return;
                }
                if (lbl_80405F6C > 0) {
                    fn_801BCEF0(lbl_803D49F4[lbl_80405F6C - 1]);
                }
                char* top = PORT_PTR(char, off + lbl_8040565C);
                S32* cnt = &lbl_80405F6C;
                unsigned long long ts = lbl_80405F48;
                int idx = *cnt;
                lbl_803D49F4[idx] = id;
                idx += 1;
                *cnt = idx;
                PORT_F(unsigned long long, top, 0x1D0) = ts;
            }
        }
    }
}
}
