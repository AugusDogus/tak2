#include "port/types.h"
extern "C" { int ts_PopInt(void*, void*); void fn_802A657C(void*, void*, int); }
extern "C" void RegisterPostScriptRestoreEntryPoint(void* a, void* b) { fn_802A657C(a, b, ts_PopInt(a, b)); }
