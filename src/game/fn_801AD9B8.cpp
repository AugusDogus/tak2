// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct {
    char pad[0x64];
    S32 cardId;
    S32 pad2;
    S32 results[2];
} MemoryCard;

int CARDDelete(int, int);
int MemoryCard__TranslateCardResult(MemoryCard *, int);

int MemoryCard__DeleteFileInSlot(MemoryCard *self, int slot) {
    int res = MemoryCard__TranslateCardResult(self, CARDDelete(slot, self->cardId));

    self->results[slot] = res;
    return res;
}
}
