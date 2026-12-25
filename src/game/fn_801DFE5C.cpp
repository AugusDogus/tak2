#include "port/types.h"
extern "C" {
extern char lbl_803D5328[];
char* ts_PopString(void* o, int ch, S32* own);
int EventNameRegistry__ResolveId(char* tbl, char* name);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Sets the channel to the entry EventNameRegistry__ResolveId finds in the global table for the name argument.
extern "C" void Event__ResolveName(char* o, int ch)
{
    int own;
    char* name = ts_PopString(o, ch, &own);
    ts_PushInt(o, ch, EventNameRegistry__ResolveId(lbl_803D5328, name));
    if (own && name) Heap_DeleteArray(name);
}
