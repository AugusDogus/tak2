#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_80278330(void* o);
void fn_801BB9E0(void* p);   // operator delete
}
// Destructor: clears, frees the buffer (+0x18) and the object when bit 0 of the flags is set.
extern "C" void fn_802782E0(char* o, int flags)
{
    fn_80278330(o);
    char* b = PORT_F(char*, o, 0x18);
    if (b) delete b;
    if (flags & 1) delete o;
}
