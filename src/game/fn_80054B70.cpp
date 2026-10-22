#include "port/types.h"
extern "C" void fn_80054A80(GP(char)*, int, int, int);

extern "C" void fn_80054B70(GP(char)* out, int a, int b) { fn_80054A80(out, a, b, 1); }
