#include "port/types.h"
extern "C" { extern S32 gFileError; int DvdFile__WaitForCompletion(S32*, int, int, int, int); }
extern "C" int DvdFile__Seek(S32* s, int off) {
    if (s[5]) { gFileError = 0xc; s[7] = 0xc; return 0; }
    gFileError = 0;
    s[6] = 1;
    s[5] = 0;
    s[7] = 0;
    if (off == s[1]) {
        if (!(s[0] & 2)) s[6] = 0;
        return 1;
    }
    if (off > s[2]) {
        s[6] = 0;
        gFileError = 2;
        s[7] = 2;
        return 0;
    }
    if ((off & 3) != 0) {
        gFileError = 2;
        s[6] = 0;
        return 0;
    }
    s[1] = off;
    if (s[0] & 2) return 1;
    return DvdFile__WaitForCompletion(s, -1, 0, 0, 0);
}
