#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
char* ts_PopActor(void* o, int ch, int stop);
int ts_GetVarInt(char* blk, int w, char* name);
void ts_PushInt(void* o, int ch, int v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Sets the channel to the result of ts_GetVarInt for the entry's data block, an integer and the name argument.
extern "C" void Actor__ActorGetAnimScriptVarInt(char* o, int ch)
{
    int own;
    int w = ts_PopInt(o, ch);
    char* name = ts_PopString(o, ch, &own);
    char* e = ts_PopActor(o, ch, 0);
    int h = ts_GetVarInt(PORT_F(char*, e, 0x80), w, name);
    ts_PushInt(o, ch, h);
    if (own && name) Heap_DeleteArray(name);
}
