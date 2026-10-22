#include "port/types.h"
extern "C" void fn_802BDA0C(int, U16*, int);
extern "C" void fn_80302F10(int x, int a, U16* s, int n, int add) { U16 buf[12]; U16* d = buf; for (int i = 0; i < n; i++) *d++ = *s++ + add; fn_802BDA0C(a, buf, (U16)n); }
