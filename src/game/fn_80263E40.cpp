#include "port/types.h"
#include "game/vtab.h"
// Copies the path with backslashes turned into slashes.
extern "C" void fn_80263E40(const unsigned char* s, unsigned char* d)
{
    unsigned char c = *s;
    if (c) do {
        if (c == 0x5c) *d = 0x2f;
        else *d = c;
        c = *++s;
        d++;
    } while (c);
    *d = 0;
}
