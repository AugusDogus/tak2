#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_8026A61C(void* p);
int fn_80268480(void* p);
int SfxPlayer__StopVoice(int a, void* p);
int VoiceHandle__Destroy(void* p, int v);
}
// Releases the entry (+0x20): through the owner when it resolves, else directly.
extern "C" void EnvSoundSource__StopVoice(char* o)
{
    if (PORT_F(S32, o, 0x20)) {
        char* h = fn_8026A61C(PORT_F(char*, o, 0x20));
        if (h) {
            SfxPlayer__StopVoice(fn_80268480(h), o + 0x20);
        } else {
            if (PORT_F(S32, o, 0x20)) VoiceHandle__Destroy(PORT_F(char*, o, 0x20), 3);
            PORT_F(char*, o, 0x20) = h;
        }
    }
}
