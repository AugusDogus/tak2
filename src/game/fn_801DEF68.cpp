#include "port/types.h"
extern "C" { void* ts_PopString(void*, void*, S32*); void Heap_DeleteArray(void*); }
extern "C" void ScriptPrintConsole(void* a, void* b) {
    int k;
    void* r = ts_PopString(a, b, &k);
    if (k && r) Heap_DeleteArray(r);
}
