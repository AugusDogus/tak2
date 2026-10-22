// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
// Collects the non-zero entries of the pair at +0x3c that differ from the main one (+8) into the 3-slot list at +0x44 (main first), zero filling the rest.
extern "C" void fn_801FCC98(char* o)
{
    int n = 0;
    S32* dst = (S32*)(o + 0x44);
    if (PORT_F(S32, o, 8)) {
        PORT_F(S32, o, 0x44) = PORT_F(S32, o, 8);
        n = 1;
    }
    S32* src = (S32*)(o + 0x3c);
    S32* end = (S32*)(o + 0x40);
    S32* d = dst + n;
    do {
        int v = *src++;
        if (v && v != PORT_F(S32, o, 8)) {
            *d++ = v;
            n++;
        }
    } while (src <= end);
    if (n > 2) return;
    S32* z = dst + n;
    int k = 3 - n;
    do { *z++ = 0; } while (--k);
}
