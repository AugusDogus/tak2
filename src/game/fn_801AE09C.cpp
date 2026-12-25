// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct {
    char pad[0xC];
    GP(char) owner;
    char pad2[0x64 - 0x10];
    S32 cardId;
    S32 pad3;
    S32 results[2];
} MemoryCard;

int CARDGetMemSize(int, U16 *);
int MemoryCard__TranslateCardResult(MemoryCard *, int);

int MemoryCard__GetCapacityInSlot(MemoryCard *self, int slot, S32 *out) {
    U16 info[4];
    int r;
    int res;
    char *vt;

    r = CARDGetMemSize(slot, info);
    vt = self->owner;
    *out = PORT_FNAT(int, (void *, int), vt, 0x34)((char *)self + PORT_F(S16, vt, 0x30), info[0] << 17);
    res = MemoryCard__TranslateCardResult(self, r);
    self->results[slot] = res;
    return res;
}
}
