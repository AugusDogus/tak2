#include "port/types.h"
extern "C" {
int fn_80274C38(void* p, int z);
int MemFree(void* p);
void Heap_Delete(void* p);    // operator delete
}
// Release: the owner at +0xc if there is one (fn_80274C38), else the buffer at +0x14. Deleting form when flags & 1.
extern "C" void Partition__Destroy(char* o, int flags)
{
    if (PORT_F(void*, o, 0xc)) fn_80274C38(PORT_F(void*, o, 0xc), 0);
    else if (PORT_F(void*, o, 0x14)) MemFree(PORT_F(void*, o, 0x14));
    if (flags & 1) Heap_Delete(o);
}
