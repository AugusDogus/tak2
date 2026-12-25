#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/widget.h"
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
struct LevelInfo { char pad[0x8]; GP(const char) name; char pad2[0x14]; U32 flags; char pad3[0x10]; };
extern LevelInfo gLevels[];

}
#define DINKY(off) F(Widget*, F(char*, gGame, 0xdc), off)

// Script: show the selected level's name in the dinky level widget (+0x88).
extern "C" void DinkyTemple__ShowSelectedMiniGameName(void) {
    Widget* w = DINKY(0x88);
    if (w) {
        w->SetText(gLevels[F(int, gGame, 0xb0)].name);
        DINKY(0x88)->Show();
        DINKY(0x88)->Refresh();
    }
}
