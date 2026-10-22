#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80405788;
extern GP(char) lbl_80404EDC;
void fn_802602B8(char*, float);
void fn_802605D0(char*, float);
void fn_80260538(char*);
int fn_80190E70(const char*);
void fn_8025DC20(char*, char*, int, float, float);
}
struct WorldDef { char pad[0xc]; GP(char) ambience; char pad10[0x34 - 0x10]; };
extern "C" WorldDef lbl_80399440[];
struct LevelInfo { S32 pad0; S32 world; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; };
// Sound setup for the level (optionally resetting the mixer), then start the world's ambience (owns its literals).
extern "C" void fn_8006D520(Game* g, int init)
{
    if (init) {
        fn_802602B8(lbl_80405788, 1.0f);
        char* s = lbl_80405788;
        F(int, s, 0x7c) = 0;
        F(int, s, 0x88) = 30;
    }
    fn_802605D0(lbl_80405788, F(float, lbl_80404EDC, 0x140));
    fn_80260538(lbl_80405788);
    char* amb = lbl_80399440[g->info->world].ambience;
    if (fn_80190E70(amb)) fn_8025DC20(lbl_80405788, amb, 1, 4.0f, 0.0f);
}
