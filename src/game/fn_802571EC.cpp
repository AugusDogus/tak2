// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
extern char lbl_80380E80[];
extern char lbl_80380E88[];
extern int strcasecmp(const char *left, const char *right);

int SurfaceType__ParseKinetic(void *self, const char *value) {
    if (value == 0)
        return 2;
    if (strcasecmp(value, lbl_80380E80) == 0)
        return 0;
    if (strcasecmp(value, lbl_80380E88) == 0)
        return 1;
    return 2;
}
}
