#include "port/types.h"
extern "C" { int ts_PopInt(void*, void*); void fn_800E1770(int); }
extern "C" void RR_TakAttak(void* a, void* b) { fn_800E1770(ts_PopInt(a, b) != 0); }
