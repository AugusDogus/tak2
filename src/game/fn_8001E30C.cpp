#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
extern GP(char) gDinkMeters;   // meters HUD
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
extern LevelInfo gLevels[];
void fn_800F1588(char*);
}
static inline char* Player0() {
    char* g = gWorld;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; };
static inline char* Player(unsigned i) {
    Globals* g = (Globals*)gWorld;
    return i < g->count ? g->players[i] : 0;
}

// Script: update the meters HUD with both players' health fractions (second player only in
// two-player levels).
extern "C" void DinkMeters__FightUpdate(void) {
    char* h = gDinkMeters;
    if (h) {
        char* g = gWorld;
        char* p = F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
        char* g2 = gGame;
        F(float, h, 0x24) = F(float, p, 0x21c) / F(float, p, 0x220);
        unsigned f = gLevels[F(int, F(char*, g, 0x3a0), 0x4)].flags;
        int two = (f & 0x10) || (F(int, g2, 0xf0) && (f & 0x40));
        if (two) {
            char* q = Player(1);
            F(float, gDinkMeters, 0x240) = F(float, q, 0x21c) / F(float, q, 0x220);
        }
        fn_800F1588(gDinkMeters);
    }
}
