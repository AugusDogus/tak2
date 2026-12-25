#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int SoundChannel__IsPlaying(void* m);
void Voice__StopChannel(void* o);
}
// Finishes the object when due (time a >= +0x28), idle (+0x44 == 0), active (+0x20 == 1) and the member has stopped.
extern "C" void Voice__Update(char* o, unsigned a)
{
    if (PORT_F(S32, o, 0xc) && a >= PORT_F(U32, o, 0x28) && PORT_F(S32, o, 0x44) == 0 && PORT_F(S32, o, 0x20) == 1) {
        if (!SoundChannel__IsPlaying(PORT_F(char*, o, 8))) Voice__StopChannel(o);
    }
}
