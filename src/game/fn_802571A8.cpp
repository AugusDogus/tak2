// ppcdiff-run: PPC_POKE=a2+0=0x41423a43,a2+4=0
// ppcdiff-run: PPC_POKE=a2+0=0x41424344,a2+4=0
// ppcdiff-run: PPC_POKE=a2+0=0
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
// Splits the string at the first colon.
extern "C" char* fn_802571A8(int unused, unsigned char* s)
{
    int i = 0;
    if (s[i]) {
        unsigned char* r = s + 1;
        unsigned char c = s[i];
        do {
            if (c == 0x3a) {
                s[i] = 0;
                return (char*)r;
            }
            i++;
            r++;
            c = s[i];
        } while (c);
    }
    return 0;
}
