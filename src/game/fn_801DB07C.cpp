#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
char* ts_PopString(void* o, int ch, S32* own);
float ScriptGetVariableFloat(char* blk, int w, char* name);
void ts_PushFloat(void* o, int ch, float v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Pushes the float ScriptGetVariableFloat returns for the entry's data block and the name argument.
extern "C" void Simple__AIScriptGetFloat(char* o, int ch)
{
    int own;
    char* e = ts_PopActor(o, ch, 0);
    char* name = ts_PopString(o, ch, &own);
    float f = ScriptGetVariableFloat(PORT_F(char*, e, 0x80), 3, name);
    if (own && name) Heap_DeleteArray(name);
    ts_PushFloat(o, ch, f);
}
