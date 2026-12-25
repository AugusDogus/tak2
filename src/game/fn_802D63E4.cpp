#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int EzString__StrLen(char* s);
void* memcpy(void* d, const void* s, ...);
}
extern "C" int EzString__StrNCopy(char* d, char* s, int max)
{
    if (d) {
        *d = 0;
        if (s) {
            int n = EzString__StrLen(s) + 1;
            if (n > max) n = max;
            memcpy(d, s, n);
        }
    }
    return EzString__StrLen(d);
}
