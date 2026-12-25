#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int AmbientTrack__Differs(void* a, void* b);
int AmbientTrack__Copy(void* p, void* a);
}
// Forwards the argument to the second member when the first accepts it.
extern "C" void AmbientMixer__QueueTrack(char* o, char* a)
{
    if (AmbientTrack__Differs(a, o + 0x38)) AmbientTrack__Copy(o + 0x70, a);
}
