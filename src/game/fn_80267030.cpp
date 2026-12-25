#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void Heap_DeleteArray(void* p);   // operator delete[]
void SfxEnvPlayer__InitSourceLists(int a, void* p);
}
// Frees the two arrays of the record and reinitialises it.
extern "C" void SfxEnvPlayer__FreeSourceLists(int a, char* p)
{
    char* x = PORT_F(char*, p, 0);
    if (x) delete[] x;
    char* y = PORT_F(char*, p, 8);
    if (y) delete[] y;
    SfxEnvPlayer__InitSourceLists(a, p);
}
