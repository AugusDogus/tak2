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

}

// Script: 1 if the current level index is 25..27.
extern "C" void SandSnow__IsLevelSandOrSnow(char* a, void* b) {
    int n = F(int, F(char*, gWorld, 0x3a0), 0x4);
    int r = 0;
    if (n > 0x18) r = n <= 0x1b;
    ts_PushInt(a, b, r);
}
