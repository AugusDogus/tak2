#include "port/types.h"
extern "C" {
extern char gDataPath[];
char* ts_PopString(void* o, int ch, S32* own);
char* fn_801CBA50(char* reg, char* name, int kind, int deep);
void ts_PushInt(void* o, int ch, char* v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Sets the channel to the registry object of the name argument.
extern "C" void GetInstanceFromName(char* o, int ch)
{
    int own;
    char* name = ts_PopString(o, ch, &own);
    char* r = fn_801CBA50(gDataPath, name, 0, 0);
    if (own && name) Heap_DeleteArray(name);
    ts_PushInt(o, ch, r);
}
