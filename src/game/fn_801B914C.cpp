#include "port/types.h"
extern "C" { int fn_801B7F68(int); int fn_801B99AC(int, int, int, int, int); }
extern "C" int fn_801B914C(S32* s, int a, int b, int c, int d) {
    if (s[0] == 1) return fn_801B99AC(fn_801B7F68(s[1]), a, b, c, d);
    return fn_801B99AC(s[1], a, b, c, d);
}
