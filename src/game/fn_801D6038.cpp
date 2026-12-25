#include "port/types.h"
extern "C" {
char* ts_PopString(void* o, int ch, S32* own);
int Script__GetVariableAddress(void* o, int ch, char* name);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Sets channel ch from a name argument (looked up by Script__GetVariableAddress); frees the name when the callee handed over ownership.
extern "C" void Actor__GetVarPointer(char* o, int ch)
{
    int own;
    char* name = ts_PopString(o, ch, &own);
    int v = Script__GetVariableAddress(o, ch, name);
    ts_PushInt(o, ch, v);
    if (own && name) Heap_DeleteArray(name);
}
