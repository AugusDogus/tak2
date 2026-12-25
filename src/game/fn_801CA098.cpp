#include "port/types.h"
extern "C" {
extern S32 gSound;
extern const F32 lbl_8037B090[];
int AvatarVoice__PollSound(void* o);
void SfxLoop_Stop(void* slot);
int fn_802602B8(char* p, float f);
}
// Update then release the handle at +8; when +0xc is set, applies a constant to the global at +0xcc. Returns the update result.
extern "C" int AvatarVoice__Stop(char* o)
{
    int r = AvatarVoice__PollSound(o);
    SfxLoop_Stop(o + 8);
    if (PORT_F(S32, o, 0xc)) fn_802602B8((char*)gSound + 0xcc, lbl_8037B090[0]);
    return r;
}
