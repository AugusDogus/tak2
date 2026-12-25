// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
// Splits the string at the first colon.
extern "C" char* SurfaceType__SplitKeyValue(void* unused, char* s)
{
    for (int i = 0; s[i] != 0; i++) {
        if (s[i] == ':') {
            s[i] = 0;
            return &s[i + 1];
        }
    }
    return 0;
}
