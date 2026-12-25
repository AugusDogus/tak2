// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void* dblFindSection(int, void*, void*, int);
int Database__GetTypedObjectCount(void* db, int type, void* key) {
    U16* o = (U16*)dblFindSection(type & 0xFFFF, key, db, 0);
    int n;
    if (o == 0) n = 0;
    else n = *o;
    return n;
}
}
