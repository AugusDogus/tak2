#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_80268844(void* p, int v);
void VoiceHandle__Free(void* o);
}
// Releases the owner (+0), and moves the object to the free list when bit 0 of the flags is set.
extern "C" int VoiceHandle__Destroy(char* o, int flags)
{
    char* p = PORT_F(char*, o, 0);
    if (p) fn_80268844(p, 0);
    if (flags & 1) VoiceHandle__Free(o);
}
