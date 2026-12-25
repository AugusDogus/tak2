// ppcdiff-run: PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void* fn_80274F60(int, void*, void*, int);
int fn_80272C30(void* db, int type, void* key) {
    U16* o = (U16*)fn_80274F60(type & 0xFFFF, key, db, 0);
    int n;
    if (o == 0) n = 0;
    else n = *o;
    return n;
}
}
