#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
char* ts_PopString(void* o, int ch, S32* own);
int ts_GetVarInt(char* blk, int w, char* name);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Sets the channel to the result of ts_GetVarInt for the entry's data block and the name argument.
extern "C" void Simple__AIScriptGetInt(char* o, int ch)
{
    int own;
    char* e = ts_PopActor(o, ch, 0);
    char* name = ts_PopString(o, ch, &own);
    int h = ts_GetVarInt(PORT_F(char*, e, 0x80), 3, name);
    if (own && name) Heap_DeleteArray(name);
    ts_PushInt(o, ch, h);
}
