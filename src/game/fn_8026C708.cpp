#include "port/types.h"
#include "game/vtab.h"
extern "C" void Heap_DeleteArray(void* p);   // operator delete[]
struct Ch { char d[0x14]; virtual void Free(int flags); };   // vptr at +0x14, slot 0
// Destructor: frees the name, the item list (+0xc, items released through their virtual) and the object when bit 0 of the flags is set.
extern "C" void PathGroup__Destroy(char* o, int flags)
{
    char* nm = PORT_F(char*, o, 0);
    if (nm) delete[] nm;
    char* n = PORT_F(char*, o, 0xc);
    if (n) do {
        Ch* it = PORT_F(Ch*, n, 0);
        char* next = PORT_F(char*, n, 4);
        if (it) it->Free(3);
        delete n;
        n = next;
    } while (n);
    if (flags & 1) delete o;
}
