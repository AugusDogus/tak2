#include "port/types.h"
extern "C" { int DvdFile__Seek(int, int); int FileStream__Seek(int, int, int); }
extern "C" int fn_801B9010(S32* s, int off) {
    if (s[0] == 1) return FileStream__Seek(s[1], off, 2);
    return DvdFile__Seek(s[1], off);
}
