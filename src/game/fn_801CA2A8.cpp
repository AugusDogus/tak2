#include "port/types.h"
extern "C" {
extern const F32 lbl_8037B094[];
extern const F32 lbl_8037B098[];
int Sfx_Play2D(void* a, float f1, void* out, float f2);
int Sfx_Play3D(void* a, int b, float f1, float f2, void* out);
int Sound__SetHandleVolumeAndPitch(void* h, float f1, float f2);
}
// Start a looping sound a (optionally variant `which`); sets its volume to vol and returns the handle (0 on failure).
extern "C" void* AvatarVoice__PlaySound(void* self, void* a, int which, float f1, float vol)
{
    void* h;
    int ok;
    if (which == 0) ok = Sfx_Play2D(a, f1, &h, lbl_8037B094[0]);
    else ok = Sfx_Play3D(a, which, f1, lbl_8037B094[0], &h);
    void* r;
    if (ok) {
        Sound__SetHandleVolumeAndPitch(h, vol, lbl_8037B098[0]);
        r = h;
    } else
        r = 0;
    return r;
}
