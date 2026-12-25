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

void fn_800F09C4(void*, int);           // meters dtor
}

// Script: destroy the meters HUD.
extern "C" void DinkMeters__ArenaEnd(void) {
    if (gDinkMeters) {
        fn_800F09C4(gDinkMeters, 3);
        gDinkMeters = 0;
    }
}
