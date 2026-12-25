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
int CARDFreeBlocks(int, S32*, S32*);
int MemoryCard__TranslateCardResult(MemoryCard*, int);
}
extern "C" int MemoryCard__GetFreeSpaceInSlot(MemoryCard* self, int slot, S32* outA, S32* outB)
{
    S32 b;
    S32 a;
    int r = CARDFreeBlocks(slot, &a, &b);
    *outA = b;
    char* vt = self->owner;
    *outB = PORT_FNAT(int, (void*, int), vt, 0x34)((char*)self + PORT_F(S16, vt, 0x30), a);
    int res = MemoryCard__TranslateCardResult(self, r);
    self->results[slot] = res;
    return res;
}
