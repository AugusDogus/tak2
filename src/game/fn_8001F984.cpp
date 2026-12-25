#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
extern GP(char) gActorMgr;
extern S32 lbl_803A150C[];   // player colours
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
void* Heap_New(int);                 // new
int sprintf(char*, const char*, ...);     // sprintf

int fn_8006D5D8(void*, const char*, int);
void* fn_800EF000(void*, const char*, int, int, int, float, float);
}

// Script (result): show the end-of-round banner (0/1 player wins, 2 you win, 3 lose, 4 tie),
// play the winner's character line and count the win.
extern "C" void DinkyGames__ShowWinLossMessage(char* a, void* b) {
    char buf[0x40];
    int w = 0;
    int r = ts_PopInt(a, b);
    switch (r) {
    case 4:
        sprintf(buf, "Tie Game");
        F(int, F(char*, gGame, 0xdc), 0x94) = 2;
        w = 2;
        break;
    case 0:
    case 1:
        sprintf(buf, "Player %d Wins", r + 1);
        F(int, F(char*, gGame, 0xdc), 0x94) = r;
        w = r;
        break;
    case 2:
        sprintf(buf, "You Win");
        F(int, F(char*, gGame, 0xdc), 0x94) = w;
        break;
    case 3:
        sprintf(buf, "Sorry, Try Again");
        F(int, F(char*, gGame, 0xdc), 0x94) = 1;
        w = 1;
        break;
    }
    char* st = F(char*, gGame, 0xdc);
    if (F(int, st, 0x94) <= 1) {
        const char* line;
        switch (F(int, st, 0x94) == 0 ? F(int, st, 0x20) : F(int, st, 0x24)) {
        case 0: default: line = "tak_080a"; break;
        case 1: line = "JBV_080"; break;
        case 2: line = "LOK_080a"; break;
        case 3: line = "jib_080"; break;
        case 4: line = "FLO_080"; break;
        case 5: line = "FAU_080"; break;
        case 6: line = "DJU_080"; break;
        case 7: line = "TLA_080"; break;
        }
        if (F(int, gGame, 0xf0) || F(int, F(char*, gGame, 0xdc), 0x94) == 0)
            fn_8006D5D8(gWorld, line, 1);
    }
    if (F(int, F(char*, gGame, 0xdc), 0x94) == 0) F(int, F(char*, gGame, 0xdc), 0x8c)++;
    if (F(int, F(char*, gGame, 0xdc), 0x94) == 1) F(int, F(char*, gGame, 0xdc), 0x90)++;
    fn_800EF000(Heap_New(0x18), buf, 0x140, 0xdc, lbl_803A150C[w], 1.0f, -1.0f);
}
