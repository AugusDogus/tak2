#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gGame;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
struct TypeId { U32 value, mask; };

int Game__GetNewRandomIntListImpl(int, int, int, int);
}

// Script (a, b, c, d): push Game__GetNewRandomIntListImpl(a, b, c, d).
extern "C" void Game__GetNewRandomIntList(char* a, void* b) {
    int p0 = ts_PopInt(a, b);
    int p1 = ts_PopInt(a, b);
    int p2 = ts_PopInt(a, b);
    int p3 = ts_PopInt(a, b);
    ts_PushInt(a, b, Game__GetNewRandomIntListImpl(p0, p1, p2, p3));
}
