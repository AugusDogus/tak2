#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals (+0x3dc players, +0x3e4 count)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument

}

static inline char* Player0() {
    char* g = gWorld;
    return 0u < F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script: player 0.
extern "C" void Game__GetAvatar(char* a, void* b) { ts_PushInt(a, b, (int)Player0()); }
