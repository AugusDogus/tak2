#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_802D6350(char* s);
void* memcpy(void* d, const void* s, ...);
}
extern "C" int fn_802D63E4(char* d, char* s, int max)
{
    if (d) {
        *d = 0;
        if (s) {
            int n = fn_802D6350(s) + 1;
            if (n > max) n = max;
            memcpy(d, s, n);
        }
    }
    return fn_802D6350(d);
}
