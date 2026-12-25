#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;
extern char* gGame;
extern char* gDinkMeters;   // meters HUD
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

void fn_800F1444(char*);
}
static inline char* Player0() {
    char* g = gWorld;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script: update the meters HUD with the player's health fraction.
extern "C" void DinkMeters__ArenaUpdate(void) {
    char* h = gDinkMeters;
    if (h) {
        char* p = Player0();
        F(float, h, 0x24) = F(float, p, 0x21c) / F(float, p, 0x220);
        fn_800F1444(h);
    }
}
