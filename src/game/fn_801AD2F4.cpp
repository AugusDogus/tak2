// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int fn_801AE11C(char*, int);
int fn_8031A294(int);
}
struct MemoryCard {
    char pad[0x6c];
    S32 results[2];
};
extern "C" int fn_801AD2F4(MemoryCard* card, int slot)
{
    int r = 13;
    if (card->results[slot] != 13) {
        r = fn_801AE11C((char*)card, fn_8031A294(slot));
        card->results[slot] = r;
    }
    return r;
}
