#include "port/types.h"
extern "C" {
void Heap_DeleteArray(void* p);   // operator delete[]
int BoneChain__ClearBones(void* o);
}
// Frees the array (+0x3c) and runs the base clear.
extern "C" int fn_80248D70(char* o)
{
    char* a = PORT_F(char*, o, 0x3c);
    if (a) delete[] a;
    PORT_F(S32, o, 0x3c) = 0;
    return BoneChain__ClearBones(o);
}
