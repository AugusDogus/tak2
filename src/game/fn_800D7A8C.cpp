#include "port/types.h"
extern "C" int fn_800D7DD8(int);
extern "C" int fn_800D7A8C(char* a, char* b) { if (!a) return 0; if (!b) return 1; int x = fn_800D7DD8(PORT_F(S32, a, 0x824)); return x > fn_800D7DD8(PORT_F(S32, b, 0x824)); }
