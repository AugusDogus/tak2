// ppcdiff-run: PPC_POKE=a1+0x10=2,a1+0x1c=0
// ppcdiff-run: PPC_POKE=a1+0x10=2,a1+0x1c=0x7fffffff,a1+0x20=0,a1+0x18=0x92000000,0x92000000=5 PPC_RET=fn_801AB5F4=0
// ppcdiff-run: PPC_POKE=a1+0x10=2,a1+0x1c=0x7fffffff,a1+0x20=0,a1+0x18=0x92000000,0x92000000=0xffffffff PPC_RET=fn_801AB5F4=0
// ppcdiff-run: PPC_POKE=a1+0x10=3
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
char* fn_801B8C10(char*, void*, S32*);
int fn_801AB5F4(char*, char*);
void fn_801BAC74(char*);
extern S32 lbl_803D5260[];
extern S32 lbl_8040564C;
extern S32 lbl_80405650;
}
extern "C" void fn_801AB624(char* p)
{
    if (PORT_F(S32, p, 0x10) == 2) {
        if (PORT_F(S32, p, 0x1c) == 0) {
            S32 size[2];
            char* data = fn_801B8C10(p + 0x24, p + 0x1c, size);
            PORT_F(GP(char), p, 0x14) = data;
            PORT_F(GP(char), p, 0x18) = data;
            lbl_8040564C = 1;
        }
        int n = fn_801AB5F4(p, PORT_F(GP(char), p, 0x18));
        int pos = PORT_F(S32, p, 0x20);
        char* cur = PORT_F(GP(char), p, 0x18);
        int newPos = pos + n;
        int end = PORT_F(S32, p, 0x1c);
        PORT_F(S32, p, 0x20) = newPos;
        char* next = cur + n;
        PORT_F(GP(char), p, 0x18) = next;
        int v = *(S32*)(cur + n);
        lbl_80405650 = v;
        PORT_F(GP(char), p, 0x18) = next + 4;
        PORT_F(S32, p, 0x20) = newPos + 4;
        if (newPos + 4 >= end || v == -1) {
            PORT_F(S32, p, 0x10) = 3;
            fn_801BAC74(PORT_F(GP(char), p, 0x14));
            lbl_8040564C = 0;
            lbl_80405650 = lbl_803D5260[0];
        }
    }
}
