#include "port/types.h"
extern "C" { int fn_801B7F34(int); void fn_801B93A0(int); }
extern "C" int FileHandle__Close(S32* s) {
    if (s[0] == 1) fn_801B7F34(s[1]);
    else fn_801B93A0(s[1]);
    s[0] = 0;
    return 1;
}
