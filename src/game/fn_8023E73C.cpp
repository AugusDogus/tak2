#include "port/types.h"
extern "C" {
extern char lbl_80381460[];
void Heap_DeleteArray(void* p);   // operator delete[]
}
struct Ch { char d[0x34]; virtual void Free(int flags); };   // vptr at +0x34, slot 0
// Destructor: frees the two arrays (+0xc, +4), releases the child (+0) and frees the object when bit 0 of the flags is set.
extern "C" void BoneChain__DestroyBase(char* o, int flags)
{
    PORT_F(char*, o, 0x34) = lbl_80381460;
    char* a = PORT_F(char*, o, 0xc);
    if (a) delete[] a;
    char* b = PORT_F(char*, o, 4);
    if (b) delete[] b;
    Ch* c = PORT_F(Ch*, o, 0);
    if (c) c->Free(3);
    if (flags & 1) delete o;
}
