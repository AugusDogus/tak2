#include "port/types.h"
extern "C" { extern S32 lbl_804070D0; void fn_80314AC4(int a, int b); void fn_80314A9C(int a, int b); int fn_8026B3FC(float f); }
struct O { char pad[0x37c]; S32 c37c; F32 f380; };
extern "C" int fn_80261E80(O* o, int a, int b, int c) {
    if (a) {
        if (o->c37c == 0) fn_80314AC4(a, lbl_804070D0);
        else {
            if (b) {
                int v = fn_8026B3FC(o->f380);
                fn_80314AC4(a, lbl_804070D0 * v / -10000);
            } else fn_80314AC4(a, lbl_804070D0);
            if (c == 0) fn_80314A9C(a, lbl_804070D0);
        }
    }
    return 1;
}
