#include "port/types.h"
#include "game/vtab.h"
extern "C" int SoundChannel__Resume(void* m);
// When active, resumes the member (+8); clears the paused flag (+0x44).
extern "C" void fn_802689A8(char* o)
{
    if (PORT_F(S32, o, 0x20) == 1) SoundChannel__Resume(PORT_F(char*, o, 8));
    PORT_F(S32, o, 0x44) = 0;
}
