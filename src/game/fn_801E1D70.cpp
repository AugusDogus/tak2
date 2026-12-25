// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
char *Attr_ReadString(void *, char *, char *);
int strcmp(const char *, const char *);
extern char lbl_8037CA90[];
extern char lbl_8037CA9C[];

char *PropertyStream__ReadEnvName(void *arg0) {
    void *p = arg0;
    char *s;

    if (*(S32 *)p == 0) {
        return 0;
    }
    s = Attr_ReadString(p, lbl_8037CA90, lbl_8037CA90);
    if (strcmp(s, lbl_8037CA9C) == 0) {
        return 0;
    }
    return s;
}
}
