#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void SoundDriver__ReleaseAxVoice(void* a, void* b);
void Heap_Delete(void* p);   // operator delete
}
// Destructor: releases the record and frees the object when bit 0 of the flags is set.
extern "C" void SoundChannel__Destroy(char* o, int flags)
{
    char* p = PORT_F(char*, o, 0x14);
    char* b = PORT_F(char*, o, 0x1c);
    SoundDriver__ReleaseAxVoice(PORT_F(char*, PORT_F(char*, p, 0), 0), b);
    if (flags & 1) delete o;
}
