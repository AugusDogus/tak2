// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int fn_8026C034(void);
void *fn_8026C3A4(int, char *, int);
int fn_802E6394(void *, void *, void *);
int fn_802DF6A0(void *self, void *arg1, char *arg2) {
    int pm; void *path1; void *path2;
    pm = fn_8026C034();
    if (pm == 0) return 0;
    path1 = fn_8026C3A4(pm, arg2 + 24, -1);
    path2 = fn_8026C3A4(pm, arg2 + 56, -1);
    if ((path1 == 0) || (path2 == 0)) return 0;
    return fn_802E6394(arg1, path1, path2);
}
}
