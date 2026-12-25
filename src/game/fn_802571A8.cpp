// ppcdiff-run: PPC_POKE=a2+0=0x41423a43,a2+4=0
// ppcdiff-run: PPC_POKE=a2+0=0x41424344,a2+4=0
// ppcdiff-run: PPC_POKE=a2+0=0
// ppcdiff-run: PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
// Splits the string at the first colon.
extern "C" char* fn_802571A8(void* unused, char* s)
{
    for (int i = 0; s[i] != 0; i++) {
        if (s[i] == ':') {
            s[i] = 0;
            return &s[i + 1];
        }
    }
    return 0;
}
