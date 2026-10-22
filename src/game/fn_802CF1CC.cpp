#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_802CF1CC(char* o)
{
    S32* p = (S32*)(o + 0x10000 - 0x559c);
    int r = *p;
    *p = 0x80000000;
    return r;
}
