#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80381C18[];
int SoundDriver__ApplyReverbSend(void* a, void* h, int b, int c);
}
// Records the signs of the two arguments (+0x20, +0x24) and forwards the handle; returns 1.
extern "C" int SoundChannel__SetEffectSend(char* o, float a, float b)
{
    char* p = PORT_F(char*, o, 0x14);
    char* c = PORT_F(char*, o, 0x1c);
    float k = lbl_80381C18[0];
    PORT_F(S32, o, 0x20) = a > k;
    PORT_F(S32, o, 0x24) = b > k;
    SoundDriver__ApplyReverbSend(PORT_F(char*, PORT_F(char*, p, 0), 0), PORT_F(char*, c, 8), PORT_F(S32, o, 0x20), PORT_F(S32, o, 0x24));
    return 1;
}
