#include "port/types.h"
extern "C" { int fn_802AB650(void*, void*); void fn_802A5DB4(void*, void*, int); }
extern "C" void fn_801D874C(void* a, void* b) { fn_802A5DB4(a, b, fn_802AB650(a, b)); }
