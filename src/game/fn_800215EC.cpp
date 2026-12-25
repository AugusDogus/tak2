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

// Script: match state for the round format (+0x7c = best of 3/5/7): 1 once anyone has won a
// round, 2 once someone has won the match.
extern "C" void DinkyTemple__GetRoundsTarget(char* a, void* b) {
    int r = 0;
    char* st = F(char*, gGame, 0xdc);
    int w0 = F(int, st, 0x8c);
    int w1 = F(int, st, 0x90);
    switch (F(int, st, 0x7c)) {
    case 3:
        if (w0 > 0 || w1 > 0) r = 1;
        if (w0 > 1 || w1 > 1) r = 2;
        break;
    case 5:
        if (w0 > 2 || w1 > 2) r = 1;
        if (w0 > 3 || w1 > 3) r = 2;
        break;
    case 7:
        if (w0 > 2 || w1 > 2) r = 1;
        if (w0 > 4 || w1 > 4) r = 2;
        break;
    }
    ts_PushInt(a, b, r);
}
