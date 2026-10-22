#include "port/types.h"
extern "C" { int fn_802AB650(void*, void*); void fn_800E1770(int); }
extern "C" void fn_80005ABC(void* a, void* b) { fn_800E1770(fn_802AB650(a, b) != 0); }
