// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct Sec { S32 h1[15]; S32 h2[100]; char pad[476 - 60 - 400]; char name[552 - 476]; } Sec;
void fn_801B77D8(char *, ...);
void fn_801C1A48(void *, char *, ...);
void fn_801BCE44(int);
void fn_801BCD70(int);
extern char lbl_8037A0C0[];
extern char lbl_8037A0D8[];
extern char lbl_8037A0F0[];
extern char lbl_8037A0FC[];
extern GP(char) lbl_803A6B34[];
extern GP(Sec) lbl_8040565C;
extern GP(S32) lbl_80405660;
extern S32 lbl_80405668;
extern S32 lbl_8040566C;
extern S32 lbl_80405670;
extern S32 lbl_80405674;
extern S32 lbl_80405678;
extern GP(void) lbl_804056A0;
extern S32 lbl_80405F64;
extern S32 lbl_80405F68;
extern S32 lbl_80405F6C;

void fn_801BCAAC(void) {
    int i;
    int n;
    int k;
    int j;
    if (lbl_8040565C != 0) {
        if (lbl_80405678 != 0) {
            i = 0;
            fn_801B77D8(lbl_8037A0C0);
            fn_801C1A48(lbl_804056A0, lbl_8037A0D8);
            for (; i < lbl_80405F64; i++) {
                fn_801B77D8(lbl_8037A0F0, lbl_803A6B34[i % 6], lbl_8040565C[lbl_80405660[i]].name);
                fn_801C1A48(lbl_804056A0, lbl_8037A0FC, lbl_803A6B34[i % 6], lbl_8040565C[lbl_80405660[i]].name);
            }
            lbl_80405678 = 0;
        }
        if (lbl_80405F68 != 0) {
            fn_801BCE44(0);
            n = lbl_80405668;
            if (n > 0) {
                char *dst = (char *) lbl_8040565C + 60 + lbl_80405670 * 4;
                char *src = (char *) lbl_8040565C + lbl_8040566C * 4;
                for (i = n; i != 0; i--) {
                    *(S32 *) dst = *(S32 *) src;
                    src += 552;
                    dst += 552;
                }
            }
            lbl_80405670++;
            if (lbl_80405670 > 99) {
                lbl_80405670 = 0;
                lbl_80405674 = 1;
            }
        }
        lbl_80405F68 = 1;
        lbl_8040566C++;
        if (lbl_8040566C > 14) {
            lbl_8040566C = 0;
        }
        n = lbl_80405668;
        if (n > 0) {
            char *p = (char *) lbl_8040565C + lbl_8040566C * 4;
            for (i = n; i != 0; i--) {
                *(S32 *) p = 0;
                p += 552;
            }
        }
        lbl_80405F6C = 0;
        fn_801BCD70(0);
    }
}
}
