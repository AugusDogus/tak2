#include "port/types.h"
extern "C" {
extern S32 gSound;
int AvatarVoice__PollSound(void* o);
}
// Query by kind: 0 = finished, 1 = busy (when flag is set), 2 = kind is 2.
extern "C" int AvatarVoice__IsBusy(char* o, int kind, int flag)
{
    if (kind == 0) return AvatarVoice__PollSound(o) ^ 1;
    if (kind == 1) {
        if (!flag) return 1;
        int r = 0;
        bool b = PORT_F(S32, (char*)gSound, 0x14c) != 0;
        if (!b || PORT_F(S32, o, 0xc)) r = 1;
        return r;
    }
    return kind == 2;
}
