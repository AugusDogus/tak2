#include "port/types.h"
extern "C" int gFileError;
extern "C" int DvdFile__Write(void* buf, int n, S32* s) {
    if (s[5] != 0) {
        gFileError = 0xc;
        s[7] = 0xc;
        return 0;
    }
    s[3] = (int)buf;
    s[4] = n;
    s[6] = 0;
    gFileError = 9;
    s[7] = 9;
    return 0;
}
