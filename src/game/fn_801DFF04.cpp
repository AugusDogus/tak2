#include "port/types.h"
extern "C" { int fn_802AB650(void*, void*); void fn_802A6560(void*, void*, int); }
extern "C" void fn_801DFF04(void* a, void* b) { fn_802A6560(a, b, fn_802AB650(a, b)); }
