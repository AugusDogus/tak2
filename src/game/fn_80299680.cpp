#include "port/types.h"
extern "C" void fn_80299A9C(void* a, S32* b, S32* c, int d, int e, int f, float, float, float);
extern "C" void fn_80299680(void* a, float pf1, S32* b, int c, float pf2, float pf3, int d, int e) { int x = *b; int y = x; fn_80299A9C(a, &x, &y, c, d, e, pf1, pf2, pf3); }
