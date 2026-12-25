#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;              // game globals
extern GP(char) gGame;              // globals 2
extern GP(char) gSound;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
int Game__GetNewRandomIntImpl(S32*, int, int);
}

// Script (unused, x, n, m): r = Game__GetNewRandomIntImpl(&x, n, m); returns (r, x).
extern "C" void Game__GetNewRandomInt(char* a, void* b) {
    ts_PopInt(a, b);
    int x = ts_PopInt(a, b);
    int n = ts_PopInt(a, b);
    int m = ts_PopInt(a, b);
    ts_PushInt(a, b, Game__GetNewRandomIntImpl(&x, n, m));
    ts_PushInt(a, b, x);
}
