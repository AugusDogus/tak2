#include "port/types.h"
extern "C" { void* fn_802AB650(void*, void*); int fn_800B653C(void*); void fn_802AB564(void*, void*, int); }
extern "C" void fn_80008C94(void* a, void* b) { fn_802AB564(a, b, fn_800B653C(fn_802AB650(a, b))); }
