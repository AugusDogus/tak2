#include "port/types.h"
extern "C" { void fn_802AB564(void* a, int b, int c); }
extern "C" void fn_80005B84(void* a, int b) { fn_802AB564(a, b, 0); }
