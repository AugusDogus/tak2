#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
extern "C" { extern S32 lbl_8040561C; extern char lbl_803780A5[]; int fn_80190E70(const char*); void fn_801B90DC(int, const char*, int, int); }
extern "C" void fn_801B8EDC(char* src) {
    char buf[0x100];
    if (lbl_8040561C) {
        if (src[0] == '\\') src += 1;
        else if (src[0] == '.' && (unsigned char)src[1] == '\\') src += 2;
        int n = fn_80190E70(src);
        int i;
        for (i = 0; i < n; i++) {
            char c = src[i];
            if (c == '/') buf[i] = '\\';
            else {
                int d = c;
                if (*(char*)(d + (unsigned)lbl_803780A5) & 1) d = d + 0x20;
                buf[i] = d;
            }
        }
        buf[i] = 0;
        fn_801B90DC(lbl_8040561C, buf, n, 0);
        fn_801B90DC(lbl_8040561C, "\r\n", 2, 0);
    }
}
