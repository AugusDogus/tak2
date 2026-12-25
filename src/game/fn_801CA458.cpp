#include "port/types.h"
extern "C" {
extern char lbl_8037B9D8[];   // vtable
extern char gEvents[];   // global registry
int fn_801CA60C(void* set, void* node);
void EventDispatcher__UnlinkListener(void* registry, void* node);
void Heap_Delete(void* p);    // operator delete
}
// Destructor (deleting form when flags & 1): leaves its set, leaves the global registry.
extern "C" void EventListener__Destroy(char* o, int flags)
{
    PORT_F(void*, o, 0x18) = lbl_8037B9D8;
    if (PORT_F(void*, o, 0x10)) {
        fn_801CA60C(PORT_F(void*, o, 0x10), o);
        PORT_F(S32, o, 0x10) = 0;
    }
    EventDispatcher__UnlinkListener(gEvents, o);
    if (flags & 1) Heap_Delete(o);
}
