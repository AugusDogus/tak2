#include "port/types.h"
extern "C" { int fn_802AB650(void*, void*); void fn_802A657C(void*, void*, int); }
extern "C" void fn_801DFF44(void* a, void* b) { fn_802A657C(a, b, fn_802AB650(a, b)); }
