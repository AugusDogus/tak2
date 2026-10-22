#include "port/types.h"
extern "C" { int fn_80280BD0(void* a, int b, int c); }
extern "C" int fn_802B169C(void* a, int b) { return fn_80280BD0(a, b, 0x1); }
