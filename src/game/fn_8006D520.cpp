#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gSound;
extern GP(char) gGame;
int fn_802602B8(char*, float);
int fn_802605D0(char*, float);
void StreamQueue__ClearPending(char*);
int strlen(const char*);
void fn_8025DC20(char*, char*, int, float, float);
}
struct WorldDef { char pad[0xc]; GP(char) ambience; char pad10[0x34 - 0x10]; };
extern "C" WorldDef gLevels[];
struct LevelInfo { S32 pad0; S32 world; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; };
// Sound setup for the level (optionally resetting the mixer), then start the world's ambience (owns its literals).
extern "C" void fn_8006D520(Game* g, int init)
{
    if (init) {
        fn_802602B8(gSound, 1.0f);
        char* s = gSound;
        F(int, s, 0x7c) = 0;
        F(int, s, 0x88) = 30;
    }
    fn_802605D0(gSound, F(float, gGame, 0x140));
    StreamQueue__ClearPending(gSound);
    char* amb = gLevels[g->info->world].ambience;
    if (strlen(amb)) fn_8025DC20(gSound, amb, 1, 4.0f, 0.0f);
}
