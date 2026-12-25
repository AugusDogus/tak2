#include "port/types.h"
extern "C" {
char* ts_PopString(void* o, int ch, S32* own);
int fn_80251500(char* g, char* name);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Passes the name argument to fn_80251500 together with the owner's block.
extern "C" void Protagonist__AddChildOBB(char* o, int ch)
{
    int own;
    char* name = ts_PopString(o, ch, &own);
    fn_80251500(PORT_F(char*, o, 0xc8), name);
    if (own && name) Heap_DeleteArray(name);
}
