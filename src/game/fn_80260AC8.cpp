// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
extern int fn_80190E70(const char *);

void fn_80260AC8(void *unused, char *path, char *out) {
    int i = fn_80190E70(path) - 1;
    int j;
    unsigned char c;
    while (i > 0 && path[i] != '\\') {
        i--;
    }
    if (path[i] == '\\') {
        i++;
    }
    c = path[i];
    j = 0;
    while (1) {
        signed char t = c;
        if (t == 0 || t == '.') break;
        out[j] = c;
        i++;
        c = path[i];
        j++;
    }
    out[j] = 0;
}
}
