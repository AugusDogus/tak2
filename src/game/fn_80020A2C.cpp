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

// Script (on): dinky flag +0x78.
extern "C" void DinkyTemple__LockControls(char* a, void* b) {
    int on = ts_PopInt(a, b);
    F(int, F(char*, gGame, 0xdc), 0x78) = on != 0;
}
