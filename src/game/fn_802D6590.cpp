#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_802D6590(unsigned char* a, unsigned char* b)
{
    int i = 0;
    while (a[i] == b[i]) {
        if (a[i] == 0) return 0;
        i++;
    }
    int r = -1;
    if (!(((signed char)a[i] - (signed char)b[i]) > 0)) r = 0;
    return r;
}
