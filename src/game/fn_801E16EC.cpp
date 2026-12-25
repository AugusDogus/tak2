#include "port/types.h"
extern "C" {
char* ts_PopString(void* o, int ch, S32* own);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Pushes 1 when the name argument is absent or empty.
extern "C" void String__IsEmpty(char* o, int ch)
{
    int own;
    int empty = 0;
    char* name = ts_PopString(o, ch, &own);
    if (!name || !*(unsigned char*)name) empty = 1;
    if (own && name) Heap_DeleteArray(name);
    ts_PushInt(o, ch, empty);
}
