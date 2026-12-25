// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
extern char lbl_80380E80[];
extern char lbl_80380E88[];
extern int fn_80190C20(const char *left, const char *right);

int fn_802571EC(void *self, const char *value) {
    if (value == 0)
        return 2;
    if (fn_80190C20(value, lbl_80380E80) == 0)
        return 0;
    if (fn_80190C20(value, lbl_80380E88) == 0)
        return 1;
    return 2;
}
}
