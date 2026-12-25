#include "port/types.h"
extern "C" {
int fn_801C0D14(int h);
void SfxLoop_Stop(void* slot);
}
struct Handle { char pad[8]; S32 h; S32 fc; };
// Releases the handle at +8 when it is no longer valid; returns 1 while it or +0xc is still set.
extern "C" int AvatarVoice__PollSound(Handle* o)
{
    if (o->h) {
        if (!fn_801C0D14(o->h)) SfxLoop_Stop(&o->h);
    }
    int r = 0;
    if (o->h != 0 || o->fc != 0) r = 1;
    return r;
}
