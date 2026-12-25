#include "port/types.h"
extern "C" { int ts_PopInt(void*, void*); void* ts_PopString(void*, void*, S32*); void Heap_DeleteArray(void*); }
extern "C" void ScriptPrintIntConsole(void* a, void* b) {
    int k;
    ts_PopInt(a, b);
    void* r = ts_PopString(a, b, &k);
    if (k && r) Heap_DeleteArray(r);
}
