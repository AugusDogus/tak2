// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_8040584C;
extern S32 lbl_803DAA34[];
}
extern "C" void fn_802BAE90(int v)
{
    int n = lbl_8040584C;
    int j = 0;
    int i = 0;
    int cnt = n;
    if (j < n) {
        S32* d = lbl_803DAA34;
        S32* s = d;
        do {
            int x = *s++;
            if (x != v) {
                if (i != j) *d = x;
                d++;
                j++;
                cnt = n;
            }
            i++;
        } while (i < cnt);
    }
    if (j == cnt) return;
    lbl_8040584C = j;
}
