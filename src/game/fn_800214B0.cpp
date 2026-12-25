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

extern S32 lbl_80405F88;
int Rand__RangeInt(S32*, int, int);
}
struct DinkyState { char pad[0x28]; S32 levels[18]; S32 count; S32 cursor; };

// Script: pick a random dinky level that fits the player count; push its cursor.
extern "C" void DinkyTemple__RandomizeDinkyGame(char* a, void* b) {
    int i;
    char* g;
    do {
        i = Rand__RangeInt(&lbl_80405F88, 0, F(DinkyState*, gGame, 0xdc)->count - 1);
        g = gGame;
        F(int, g, 0xb0) = F(DinkyState*, g, 0xdc)->levels[i];
    } while (!F(int, g, 0xf0) ? (gLevels[F(int, g, 0xb0)].flags & 0x10)
                              : !(gLevels[F(int, g, 0xb0)].flags & 0x10) && !(gLevels[F(int, g, 0xb0)].flags & 0x40));
    F(DinkyState*, gGame, 0xdc)->cursor = i;
    ts_PushInt(a, b, i);
}
