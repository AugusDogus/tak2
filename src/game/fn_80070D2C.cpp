#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct PlayerDef { char d[0x224]; };
extern "C" {
extern GP(char) gGame;
extern PlayerDef lbl_803C57EC[];
extern S32 gRequestedLevel[];
void fn_80054A40(char*);
void fn_8011A7C4(PlayerDef*);
void fn_80070EFC(int);
void fn_800680E4(void*, int, int);
}
struct LevelInfo { char pad[0x20]; S32 state; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; };
// Leave the level (state 7): save settings, reset both player definitions, optionally restart.
extern "C" void fn_80070D2C(Game* g, int restart)
{
    char* m = gGame;
    g->info->state = 7;
    fn_80054A40(m + 0x15c);
    for (int i = 0; i < 2; i++) fn_8011A7C4(&lbl_803C57EC[i]);
    fn_80070EFC(F(int, gGame, 0x54a4));
    if (restart) fn_800680E4(g, gRequestedLevel[0], 0);
}
