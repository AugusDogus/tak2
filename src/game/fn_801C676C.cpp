#include "port/types.h"
extern "C" {
extern GP(char) lbl_804056A8;               // script blob cursor
extern GP(char) lbl_804056A0;               // variable manager
extern GP(char) lbl_804056AC;               // current group
char* fn_801C1E9C(char*, const char*);   // group by name
int fn_80190E70(const char*);            // strlen
}
// Consume group records (tag 1: name, padded to 4 bytes) from the blob, selecting each group.
extern "C" void fn_801C676C(void)
{
    char* p = lbl_804056A8;
    if (p && *(S32*)p == 1) {
        do {
            lbl_804056A8 = p + 4;
            lbl_804056AC = fn_801C1E9C(lbl_804056A0, p + 4);
            int n = (fn_80190E70(lbl_804056A8) + 4) & ~3;
            char* q = lbl_804056A8;
            lbl_804056A8 = q + n;
            p = q + n;
        } while (*(S32*)p == 1);
    }
}
