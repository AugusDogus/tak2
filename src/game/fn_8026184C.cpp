#include "port/types.h"
extern "C" {
int SoundDriver__StoreOutputMode(void*, int);
void SoundDriver__SetOutputModeGain(int);
void OSSetSoundMode(int);
void MIXSetSoundMode(int);
}
extern "C" int SoundDriver__SetOutputMode(char* o, int flag)
{
    if (!SoundDriver__StoreOutputMode(o, flag)) return 0;
    SoundDriver__SetOutputModeGain(*(S32*)(o + 8));
    if (flag == 0) {
        OSSetSoundMode(0);
        MIXSetSoundMode(0);
    } else {
        OSSetSoundMode(1);
        MIXSetSoundMode(1);
    }
    return 1;
}
