#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;
extern char* gGame;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);

void fn_801195CC(char*);
void fn_801196B0(char*);
void fn_80119740(char*);
}
static inline char* Player0() {
    char* g = gWorld;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script: form-specific player reset for forms 2, 4 and 8.
extern "C" void Avatar__StopSpiritAttack(void) {
    char* p = Player0();
    switch (F(int, gGame, 0x54b8)) {
    case 0: break;
    case 2: fn_801195CC(p); break;
    case 4: fn_801196B0(p); break;
    case 8: fn_80119740(p); break;
    }
}
