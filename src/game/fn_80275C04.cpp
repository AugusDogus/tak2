#include "port/types.h"
extern "C" {
extern S32 gLevelDbl[];
extern char lbl_803831D4[];
U16* dblFindSection(int, char*, int, int);
S32* dblGetItem(U16*, int);
int fn_80275BA0(void);
}
extern "C" void fn_80275C04(S32* src, int flag)
{
    U16* t = dblFindSection(0x60, lbl_803831D4, gLevelDbl[0], 0);
    S32* dst = src;
    if (t) {
        unsigned i = 0;
        while (i < *t) {
            S32* p = dblGetItem(t, i);
            if (flag) {
                *dst = *p;
                dst++;
            } else {
                int v = *src;
                src++;
                *p = v;
            }
            i++;
        }
    }
    fn_80275BA0();
}
