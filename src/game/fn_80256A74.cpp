#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_801CE640(void* o);
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Clears the base and frees the two arrays (+0x20, +0x24).
extern "C" void SurfacePairMap__Clear(char* o)
{
    fn_801CE640(o);
    char* a = PORT_F(char*, o, 0x20);
    if (a) delete[] a;
    char* b = PORT_F(char*, o, 0x24);
    if (b) delete[] b;
    int z = 0;
    PORT_F(S32, o, 0x14) = z;
    PORT_F(S32, o, 0x18) = z;
    PORT_F(S32, o, 0x1c) = z;
    PORT_F(S32, o, 0x20) = z;
    PORT_F(S32, o, 0x24) = z;
}
