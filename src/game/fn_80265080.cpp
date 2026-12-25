#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int SfxPlayer__StopVoice(void* a, void* p);
int AmbientTrack__Reset(void* p);
}
// Releases the two entries (+4, +8) of the owner (+0), resets the member (+0x38) and clears +0xc.
extern "C" void AmbientMixer__StopVoices(char* o)
{
    if (PORT_F(S32, o, 0)) {
        SfxPlayer__StopVoice(PORT_F(char*, o, 0), o + 4);
        SfxPlayer__StopVoice(PORT_F(char*, o, 0), o + 8);
    }
    AmbientTrack__Reset(o + 0x38);
    PORT_F(S32, o, 0xc) = 0;
}
