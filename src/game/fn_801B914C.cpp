#include "port/types.h"
extern "C" { int FileStream__GetUnderlyingHandle(int); int DvdFile__WaitForCompletion(int, int, int, int, int); }
extern "C" int fn_801B914C(S32* s, int a, int b, int c, int d) {
    if (s[0] == 1) return DvdFile__WaitForCompletion(FileStream__GetUnderlyingHandle(s[1]), a, b, c, d);
    return DvdFile__WaitForCompletion(s[1], a, b, c, d);
}
