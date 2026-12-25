// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void *dblFindSection(unsigned short a, int b, void *c, int d);
void *dblGetItem(void *a, void *b);
}
// Looks up the resource and forwards it with the value; 0 when absent.
// kind narrowed here (clrlwi 16)
extern "C" void *Database__GetTypedArrayElement(void *db, void *key, unsigned type, int idx) {
    void *o;
    o = dblFindSection((unsigned short)type, idx, db, 0);
    if (o == 0) {
        return 0;
    }
    return dblGetItem(o, key);
}
