#include "port/types.h"
extern "C" {
extern S32 lbl_803D53F4[];
extern char lbl_803831D4[];
U16* fn_80274F60(int, char*, int, int);
S32* fn_80275B34(U16*, int);
void fn_80275BA0(void);
}
extern "C" void fn_80275C04(S32* src, int flag)
{
    U16* t = fn_80274F60(0x60, lbl_803831D4, lbl_803D53F4[0], 0);
    S32* dst = src;
    if (t) {
        unsigned i = 0;
        while (i < *t) {
            S32* p = fn_80275B34(t, i);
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
