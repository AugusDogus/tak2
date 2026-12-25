#include "port/types.h"
#include "game/vtab.h"
extern "C" unsigned Instance__RemapBoneMask(unsigned mask, S32* tab)
{
    unsigned r = 0;
    int cnt = 32;
    int i = 0;
    do {
        if (mask & (1 << i)) r |= 1 << *tab;
        tab++;
        i++;
    } while (--cnt);
    return r;
}
