// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
char *fn_801E1E58(void *, char *, char *);
int fn_80190D44(const char *, const char *);
extern char lbl_8037CA90[];
extern char lbl_8037CA9C[];

char *fn_801E1D70(void *arg0) {
    void *p = arg0;
    char *s;

    if (*(S32 *)p == 0) {
        return 0;
    }
    s = fn_801E1E58(p, lbl_8037CA90, lbl_8037CA90);
    if (fn_80190D44(s, lbl_8037CA9C) == 0) {
        return 0;
    }
    return s;
}
}
