// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
extern char lbl_80405F88;
int Rand__RangeInt(void*, int, int);
}
extern "C" int Game__GetNewRandomIntListImpl(S32 *list, int n, int lo, int hi) {
    int tries = 0;
    int found;
    int r;
    int i;
    do {
        found = 0;
        r = Rand__RangeInt(&lbl_80405F88, lo, hi);
        for (i = 0; i < n; i++) {
            if (r == list[i]) {
                found = 1;
                break;
            }
        }
        tries++;
    } while (found && tries < 20);
    for (i = n - 1; i > 0; i--) {
        list[i] = list[i - 1];
    }
    list[0] = r;
}
