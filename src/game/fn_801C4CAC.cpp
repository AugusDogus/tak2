#include "port/types.h"
// Digit value of c (hex digits allowed when hex is set).
extern "C" int VarInt__ParseDigit(void* v, char c, int hex, S32* out)
{
    int d = c - '0';
    if ((unsigned char)d <= 9) {
        *out = d;
        return 1;
    }
    if (hex) {
        if ((unsigned)(c - 'a') <= 5) { *out = c - 'a' + 10; return 1; }
        if ((unsigned)(c - 'A') <= 5) { *out = c - 'A' + 10; return 1; }
    }
    return 0;
}
