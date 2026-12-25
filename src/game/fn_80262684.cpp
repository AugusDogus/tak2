#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 gMasterVolume;
extern S32 lbl_804070D0;
int fn_8026B3FC(float f);
void MIXSetInput(void* h, int v);
}
// Stores the value and sets the handle's pitch (scaled by the global, in 1/10000 units); returns 1.
// (pitch scale; the divisor is negative in the original)
extern "C" int SoundChannel__SetVolume(char* o, float f)
{
    PORT_F(F32, o, 0) = f;
    char* h = PORT_F(char*, PORT_F(char*, o, 0x1c), 8);
    if (h) {
        int v = fn_8026B3FC(f * gMasterVolume);
        int r = (lbl_804070D0 * v) / -10000;
        MIXSetInput(PORT_F(char*, PORT_F(char*, o, 0x1c), 8), r);
    }
    return 1;
}
