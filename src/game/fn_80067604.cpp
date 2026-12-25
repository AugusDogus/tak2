#include "port/types.h"
extern "C" {
extern GP(char) gSound;
int Audio__SetMasterSfxVolume(char*, float);
int Audio__SetMasterMusicVolume(char*, float);
int Audio__SetMasterDialogVolume(char*, float);
}
struct LevelInfo { char pad[0x28]; F32 a; F32 b; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; char pad3a4[0x38b0 - 0x3a4]; S32 ready; };
// Push the level's two camera values to gSound; 3 = not ready, 4 = done.
extern "C" int fn_80067604(Game* g)
{
    int r;
    if (g->ready == 0) r = 3;
    else {
        Audio__SetMasterSfxVolume(gSound, g->info->a);
        Audio__SetMasterMusicVolume(gSound, g->info->b);
        Audio__SetMasterDialogVolume(gSound, g->info->a);
        r = 4;
    }
    return r;
}
