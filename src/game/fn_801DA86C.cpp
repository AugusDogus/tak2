#include "port/types.h"
extern "C" {
char* ts_PopString(void* o, int ch, S32* own);
int fn_80207D58(char* g, char* name, int z);
void Heap_Delete(void* p);   // operator delete
}
// Passes the name argument to fn_80207D58 with the owner's block; frees the name when owned.
extern "C" void Simple__SetSurfaceType(char* o, int ch)
{
    int own;
    char* name = ts_PopString(o, ch, &own);
    fn_80207D58(PORT_F(char*, o, 0xc8), name, 0);
    if (own) Heap_Delete(name);
}
