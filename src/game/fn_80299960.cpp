// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
extern void Fade__Kill(void *fade);
typedef struct { char d[40]; } FadeEntry;
extern struct {
    char pad[112];
    S32 count;
    FadeEntry items[1];
} lbl_803D6BE0;

void Fade__KillAll(void) {
    int i;
    for (i = 0; i < lbl_803D6BE0.count; i++) {
        Fade__Kill(&lbl_803D6BE0.items[i]);
    }
}
}
