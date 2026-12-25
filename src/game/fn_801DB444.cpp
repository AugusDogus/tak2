#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
float ts_PopFloat(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
char* ts_PopActor(void* o, int ch, int stop);
void ts_SetVarFloat(char* blk, int w, char* name, float v);

void Heap_DeleteArray(void* p);   // operator delete[]
}
// Calls ts_SetVarFloat on the entry's data block with an integer, a float and the name argument.
extern "C" void Actor__ActorSetAnimScriptVarFloat(char* o, int ch)
{
    int own;
    int w = ts_PopInt(o, ch);
    float f = ts_PopFloat(o, ch);
    char* name = ts_PopString(o, ch, &own);
    char* e = ts_PopActor(o, ch, 0);
    ts_SetVarFloat(PORT_F(char*, e, 0x80), w, name, f);
    if (own && name) Heap_DeleteArray(name);
}
