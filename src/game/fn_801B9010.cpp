#include "port/types.h"
extern "C" { int fn_801B93E0(int, int); int fn_801B7E90(int, int, int); }
extern "C" int fn_801B9010(S32* s, int off) {
    if (s[0] == 1) return fn_801B7E90(s[1], off, 2);
    return fn_801B93E0(s[1], off);
}
