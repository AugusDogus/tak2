#include "port/types.h"
extern "C" {
extern char gDataPath[];
char* ts_PopString(void* o, int ch, S32* own);
char* fn_801CBA50(char* reg, char* name, int kind, int deep);
void fn_80275DD0(char* p);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Looks the name argument up in the global registry and calls fn_80275DD0 on the object found.
extern "C" void Instance__ShowByName(char* o, int ch)
{
    int own;
    char* name = ts_PopString(o, ch, &own);
    char* r = fn_801CBA50(gDataPath, name, 0, 0);
    if (r) fn_80275DD0(r);
    if (own && name) Heap_DeleteArray(name);
}
