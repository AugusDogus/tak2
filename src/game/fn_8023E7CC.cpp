#include "port/types.h"
#include "game/vtab.h"
extern "C" void Heap_DeleteArray(void* p);   // operator delete[]
// Frees the two arrays (+4, +0xc) and clears the fields; returns 0.
extern "C" int BoneChain__ClearBones(char* o)
{
    char* a = PORT_F(char*, o, 4);
    if (a) delete[] a;
    char* b = PORT_F(char*, o, 0xc);
    if (b) delete[] b;
    int z = 0;
    PORT_F(S32, o, 4) = z;
    PORT_F(S32, o, 0xc) = z;
    PORT_F(S32, o, 8) = z;
    return 0;
}
