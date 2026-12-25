#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);

void ts_SetVarInt(char* blk, int w, char* name, int v);

void Heap_DeleteArray(void* p);   // operator delete[]
}
// Calls ts_SetVarInt on the owner's data block with two channel values and the name argument.
extern "C" void Actor__SetAnimScriptVar(char* o, int ch)
{
    int own;
    int w = ts_PopInt(o, ch);
    int v = ts_PopInt(o, ch);
    char* name = ts_PopString(o, ch, &own);
    ts_SetVarInt(PORT_F(char*, PORT_F(char*, o, 0xc8), 0x80), w, name, v);
    if (own && name) Heap_DeleteArray(name);
}
