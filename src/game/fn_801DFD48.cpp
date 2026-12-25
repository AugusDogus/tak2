#include "port/types.h"
extern "C" {
char* ts_PopString(void* o, int ch, S32* own);
char* fn_801D5A28(const char* name);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Sets the channel to 1 when a global object of the name argument exists.
extern "C" void IsEnvActorFromInstanceNameAvailable(char* o, int ch)
{
    int own;
    int found = 0;
    char* name = ts_PopString(o, ch, &own);
    char* r = 0;
    if (name) r = fn_801D5A28(name);
    if (r) found = 1;
    if (own && name) Heap_DeleteArray(name);
    ts_PushInt(o, ch, found);
}
