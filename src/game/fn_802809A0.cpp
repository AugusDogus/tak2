#include "port/types.h"
#include "game/vtab.h"
extern "C" void Heap_DeleteArray(void* p);   // operator delete[]
// Frees the pointer table and clears the fields.
extern "C" void fn_802809A0(char* o)
{
    char* t = PORT_F(char*, o, 8);
    if (t) delete[] t;
    int z = 0;
    PORT_F(S32, o, 4) = z;
    PORT_F(S32, o, 8) = z;
}
