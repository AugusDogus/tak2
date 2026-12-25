// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
extern void fn_802999C0(void *fade);
typedef struct { char d[40]; } FadeEntry;
extern struct {
    char pad[112];
    S32 count;
    FadeEntry items[1];
} lbl_803D6BE0;

void fn_80299960(void) {
    int i;
    for (i = 0; i < lbl_803D6BE0.count; i++) {
        fn_802999C0(&lbl_803D6BE0.items[i]);
    }
}
}
