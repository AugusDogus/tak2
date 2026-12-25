#include "port/types.h"
extern "C" {
extern char lbl_8037B890[];   // vtable
void Heap_DeleteArray(void* p);    // operator delete[]
void EventListener__Destroy(void* o, int flags);
}
// Destructor: frees the buffer at +0x1c, then the base destructor.
extern "C" void TuningTable__Destroy(char* o, int flags)
{
    PORT_F(void*, o, 0x18) = lbl_8037B890;
    if (PORT_F(void*, o, 0x1c)) Heap_DeleteArray(PORT_F(void*, o, 0x1c));
    EventListener__Destroy(o, flags);
}
