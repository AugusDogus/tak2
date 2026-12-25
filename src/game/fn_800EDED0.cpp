#include "port/types.h"
struct Item { S32 modal; S32 slot; };
extern "C" GP(Item) lbl_803A14E4[];
extern "C" S32 lbl_804050E8;
extern "C" GP(char) lbl_80404F64;
extern "C" void fn_800682D0(char*, int, int, int);
extern "C" void fn_800EDED0(Item* p) {
    for (int i = 0; i < 10; i++) {
        if (lbl_803A14E4[i] == 0) {
            lbl_803A14E4[i] = p;
            p->slot = i;
            if (p->modal) {
                lbl_804050E8 = 1;
                fn_800682D0(lbl_80404F64, 1, 0, 0);
            }
            break;
        }
    }
}
