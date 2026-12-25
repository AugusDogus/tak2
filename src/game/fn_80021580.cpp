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

// Script: push both players' win counts.
extern "C" void DinkyTemple__GetNumberOfWins(char* a, void* b) {
    char* st = F(char*, gGame, 0xdc);
    int w1 = F(int, st, 0x90);
    ts_PushInt(a, b, F(int, st, 0x8c));
    ts_PushInt(a, b, w1);
}
