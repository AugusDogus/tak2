#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
char* ts_PopActor(void* o, int ch, int stop);
float ScriptGetVariableFloat(char* blk, int w, char* name);
void ts_PushFloat(void* o, int ch, float v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Pushes the float ScriptGetVariableFloat returns for the entry's data block, an integer and the name argument.
extern "C" void Actor__ActorGetAnimScriptVarFloat(char* o, int ch)
{
    int own;
    int w = ts_PopInt(o, ch);
    char* name = ts_PopString(o, ch, &own);
    char* e = ts_PopActor(o, ch, 0);
    float f = ScriptGetVariableFloat(PORT_F(char*, e, 0x80), w, name);
    ts_PushFloat(o, ch, f);
    if (own && name) Heap_DeleteArray(name);
}
