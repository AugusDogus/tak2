#include "port/types.h"
extern "C" { int fn_800E1A1C(void*); void fn_802AB564(void*, void*, int); }
extern "C" void fn_80005A54(void* a, void* b) { fn_802AB564(a, b, fn_800E1A1C(a)); }
