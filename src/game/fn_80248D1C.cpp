#include "port/types.h"
extern "C" {
extern char lbl_80381418[];
void Heap_DeleteArray(void* p);   // operator delete[]
void BoneChain__DestroyBase(void* o, int flags);
}
// Destructor: restores the table, frees the array (+0x3c) and runs the base destructor.
extern "C" void DynamicBoneChain__Destroy(char* o, int flags)
{
    char* a = PORT_F(char*, o, 0x3c);
    PORT_F(char*, o, 0x34) = lbl_80381418;
    if (a) delete[] a;
    BoneChain__DestroyBase(o, flags);
}
