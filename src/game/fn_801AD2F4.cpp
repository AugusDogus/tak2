// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int MemoryCard__TranslateCardResult(char*, int);
int CARDFormat(int);
}
struct MemoryCard {
    char pad[0x6c];
    S32 results[2];
};
extern "C" int MemoryCard__FormatSlot(MemoryCard* card, int slot)
{
    int r = 13;
    if (card->results[slot] != 13) {
        r = MemoryCard__TranslateCardResult((char*)card, CARDFormat(slot));
        card->results[slot] = r;
    }
    return r;
}
