#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void LightMgr__Clear(void* o);
void Heap_Delete(void* p);   // operator delete
}
// Destructor: clears, frees the buffer (+0x18) and the object when bit 0 of the flags is set.
extern "C" void LightMgr__Destroy(char* o, int flags)
{
    LightMgr__Clear(o);
    char* b = PORT_F(char*, o, 0x18);
    if (b) delete b;
    if (flags & 1) delete o;
}
