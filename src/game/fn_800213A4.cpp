#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gGame;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
struct LevelInfo { char pad[0x8]; GP(const char) name; char pad2[0x14]; U32 flags; char pad3[0x10]; };
extern LevelInfo gLevels[];

}

// Script (player): count a win for player 0 (+0x8c) or 1 (+0x90).
extern "C" void DinkyTemple__IncrementNumberofWins(char* a, void* b) {
    if (ts_PopInt(a, b) == 0) F(int, F(char*, gGame, 0xdc), 0x8c)++;
    else F(int, F(char*, gGame, 0xdc), 0x90)++;
}
