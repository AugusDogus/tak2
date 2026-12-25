#include "port/types.h"
extern "C" {
int ts_PopString(void* o, int ch, S32* own);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Reads two name arguments (sharing one ownership flag) and frees them.
extern "C" void ScriptPrintStringConsole(char* o, int ch)
{
    int own;
    int a = ts_PopString(o, ch, &own);
    int b = ts_PopString(o, ch, &own);
    if (own) {
        if (b) Heap_DeleteArray((void*)b);
        if (a) Heap_DeleteArray((void*)a);
    }
}
