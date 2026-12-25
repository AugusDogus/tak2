#include "port/types.h"
extern "C" {
extern char gDataPath[];
char* ts_PopString(void* o, int ch, S32* own);
char* fn_801CBA50(char* reg, char* name, int kind, int deep);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Sets the channel to 1 when the global registry has an object of the name argument, else 0.
extern "C" void Instance__ExistsByName(char* o, int ch)
{
    int own;
    char* name = ts_PopString(o, ch, &own);
    if (fn_801CBA50(gDataPath, name, 0, 0) == 0) ts_PushInt(o, ch, 0);
    else ts_PushInt(o, ch, 1);
    if (own && name) Heap_DeleteArray(name);
}
