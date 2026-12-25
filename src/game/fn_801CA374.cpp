#include "port/types.h"
extern "C" {
extern char lbl_8037B988[];   // vtable
int MemFree(void* p);
void Heap_Delete(void* p);    // operator delete
}
struct Child { char pad[0x24]; virtual ~Child(); };
// Destructor (deleting form when flags & 1): destroys the child at +4, frees the buffer at +0.
extern "C" void fn_801CA374(char* o, int flags)
{
    Child* c = PORT_F(Child*, o, 4);
    PORT_F(void*, o, 8) = lbl_8037B988;
    if (c) delete c;
    if (PORT_F(void*, o, 0)) MemFree(PORT_F(void*, o, 0));
    if (flags & 1) Heap_Delete(o);
}
