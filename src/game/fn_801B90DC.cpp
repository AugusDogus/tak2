#include "port/types.h"
extern "C" { extern S32 gFileError; int DvdFile__Write(void*, int, int); }
extern "C" int FileHandle__Write(S32* s, void* buf, int n, S32* err) {
    if (s[0] == 1) {
zero:
        return 0;
    }
    if (DvdFile__Write(buf, n, s[1])) return 1;
    if (err) *err = gFileError;
    goto zero;
}
