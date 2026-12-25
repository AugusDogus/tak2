#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;
extern char* gGame;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);

extern int lbl_80404E08;
}

// Script (on): lbl_80404E08 = on != 0.
extern "C" void Tlaloc__FinalFightParams(char* a, void* b) {
    lbl_80404E08 = ts_PopInt(a, b) != 0;
}
