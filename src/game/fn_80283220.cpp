// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void *fn_80273A7C(void *);
void *fn_80274FA8(int, void *, int);
void *fn_80275B34(void *, unsigned int);
void fn_802832F0(void *, void *, void *);

int fn_80283220(U16 *arg0, void *arg1, GP(void) *arg2, S32 *arg3) {
    unsigned int i;
    void *found;
    void *sp8;

    if (PORT_F(U16, arg1, 2) & 1) {
        *arg2 = 0;
        *arg3 = 0;
        return 1;
    }
    i = 0;
    found = fn_80274FA8(96, fn_80273A7C(arg1), 0);
    sp8 = fn_80275B34(arg0, *arg0);
    if (i < *arg0) {
        do {
            fn_802832F0(fn_80275B34(arg0, i++), found, &sp8);
        } while (i < *arg0);
    }
    PORT_F(U16, arg1, 2) &= (unsigned short)~1;
    *arg2 = arg0;
    *arg3 = PORT_F(S32, arg1, 4);
    return 1;
}
}
