#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
char* ts_PopActor(void* o, int ch, int stop);
void ts_SetVarInt(char* blk, int w, char* name, int v);

void Heap_DeleteArray(void* p);   // operator delete[]
}
// As Actor__SetAnimScriptVar on the entry of the channel.
extern "C" void Actor__ActorSetAnimScriptVar(char* o, int ch)
{
    int own;
    int w = ts_PopInt(o, ch);
    int v = ts_PopInt(o, ch);
    char* name = ts_PopString(o, ch, &own);
    char* e = ts_PopActor(o, ch, 0);
    ts_SetVarInt(PORT_F(char*, e, 0x80), w, name, v);
    if (own && name) Heap_DeleteArray(name);
}
