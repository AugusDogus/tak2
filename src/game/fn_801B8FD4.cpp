#include "port/types.h"
extern "C" { int fn_801B94C4(int); int fn_801B7F1C(int); }
extern "C" int fn_801B8FD4(S32* s) {
    if (s[0] == 1) return fn_801B7F1C(s[1]);
    return fn_801B94C4(s[1]);
}
