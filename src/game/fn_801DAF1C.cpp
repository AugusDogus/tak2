#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
char* ts_PopString(void* o, int ch, S32* own);
void Script__SetStringVariable(char* blk, int w, char* n1, char* n2);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Calls Script__SetStringVariable on the entry's data block (state byte bit 1 set meanwhile) with two names.
extern "C" void Simple__AIScriptSetString(char* o, int ch)
{
    int own1;
    int own2;
    char* e = ts_PopActor(o, ch, 0);
    char* n1 = ts_PopString(o, ch, &own1);
    char* n2 = ts_PopString(o, ch, &own2);
    PORT_F(U8, PORT_F(char*, PORT_F(char*, e, 0x80), 0xfc), 4) = PORT_F(U8, PORT_F(char*, PORT_F(char*, e, 0x80), 0xfc), 4) | 2;
    Script__SetStringVariable(PORT_F(char*, e, 0x80), 3, n1, n2);
    PORT_F(U8, PORT_F(char*, PORT_F(char*, e, 0x80), 0xfc), 4) = PORT_F(U8, PORT_F(char*, PORT_F(char*, e, 0x80), 0xfc), 4) & 0xfd;
    if (own1 && n1) Heap_DeleteArray(n1);
    if (own2 && n2) Heap_DeleteArray(n2);
}
