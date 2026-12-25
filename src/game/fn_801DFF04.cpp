#include "port/types.h"
extern "C" { int ts_PopInt(void*, void*); void fn_802A6560(void*, void*, int); }
extern "C" void RegisterPreScriptRestoreEntryPoint(void* a, void* b) { fn_802A6560(a, b, ts_PopInt(a, b)); }
