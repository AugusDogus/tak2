// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void *fn_80274F60(unsigned short a, int b, void *c, int d);
void *fn_80275B34(void *a, void *b);
}
// Looks up the resource and forwards it with the value; 0 when absent.
// kind narrowed here (clrlwi 16)
extern "C" void *fn_80272C78(void *db, void *key, unsigned type, int idx) {
    void *o;
    o = fn_80274F60((unsigned short)type, idx, db, 0);
    if (o == 0) {
        return 0;
    }
    return fn_80275B34(o, key);
}
