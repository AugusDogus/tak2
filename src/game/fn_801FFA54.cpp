#include "port/types.h"
extern "C" {
extern char lbl_8037DDF8[], lbl_8037DDD8[], CRope__vtable[];
void Heap_DeleteArray(void* p);   // operator delete[]
void DynamicBoneChain__Destroy(void* m, int flags);
void CSimple__dtor(void* o, int flags);
}
struct Ch { char d[0x14]; virtual void Free(int flags); };   // vptr at +0x14, slot 0
// Destructor: restores the tables, frees the array at +0x5f4, releases the child at +0x638, destroys the member and the base.
extern "C" void CRope__dtor(char* o, int flags)
{
    char* a = PORT_F(char*, o, 0x5f4);
    PORT_F(char*, o, 0x190) = lbl_8037DDF8;
    PORT_F(char*, o, 0x1ac) = lbl_8037DDD8;
    PORT_F(char*, o, 0x30) = CRope__vtable;
    if (a) delete[] a;
    Ch* c = PORT_F(Ch*, o, 0x638);
    if (c) c->Free(3);
    DynamicBoneChain__Destroy(o + 0x40c, 2);
    CSimple__dtor(o, flags);
}
