#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
char* ts_PopString(void* o, int ch, S32* own);
float ts_PopFloat(void* o, int ch);
void ts_SetVarFloat(char* blk, int w, char* name, float v);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Calls ts_SetVarFloat on the entry's data block (state byte at +0xfc / +4 has bit 1 set meanwhile) with the name and a float channel value.
extern "C" void Simple__AIScriptSetFloat(char* o, int ch)
{
    int own;
    char* e = ts_PopActor(o, ch, 0);
    char* name = ts_PopString(o, ch, &own);
    float v = ts_PopFloat(o, ch);
    unsigned char saved = PORT_F(U8, PORT_F(char*, PORT_F(char*, e, 0x80), 0xfc), 4);
    PORT_F(U8, PORT_F(char*, PORT_F(char*, e, 0x80), 0xfc), 4) |= 2;
    ts_SetVarFloat(PORT_F(char*, e, 0x80), 3, name, v);
    PORT_F(U8, PORT_F(char*, PORT_F(char*, e, 0x80), 0xfc), 4) = saved;
    if (own && name) Heap_DeleteArray(name);
}
