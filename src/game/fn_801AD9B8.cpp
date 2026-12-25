// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct {
    char pad[0x64];
    S32 cardId;
    S32 pad2;
    S32 results[2];
} MemoryCard;

int fn_8031B610(int, int);
int fn_801AE11C(MemoryCard *, int);

int fn_801AD9B8(MemoryCard *self, int slot) {
    int res = fn_801AE11C(self, fn_8031B610(slot, self->cardId));

    self->results[slot] = res;
    return res;
}
}
