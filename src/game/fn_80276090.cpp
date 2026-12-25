// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct DatabaseObject {
    char pad0[2];
    U16 flags;
    char pad1[0x78 - 4];
    GP(GP(void)) refs;
} DatabaseObject;

void *fn_80276090(DatabaseObject *self, int index) {
    if (self->flags & 4) {
        GP(void) *table = self->refs;
        return table[index];
    }
    if (index == 0) {
        return self->refs;
    }
    return 0;
}
}
