#include "port/types.h"
extern "C" { void ts_PopFloat(void*, void*); void* ts_PopString(void*, void*, S32*); void Heap_DeleteArray(void*); }
extern "C" void ScriptPrintFloatConsole(void* a, void* b) {
    int k;
    ts_PopFloat(a, b);
    void* r = ts_PopString(a, b, &k);
    if (k && r) Heap_DeleteArray(r);
}
