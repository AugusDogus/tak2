#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

extern int lbl_80390B34[][12];
}

// Script (i, row): push table[row][i - 1].
extern "C" void DinkyDart__SetupGroup(char* a, void* b) {
    int i = ts_PopInt(a, b);
    int row = ts_PopInt(a, b);
    ts_PushInt(a, b, lbl_80390B34[row][i - 1]);
}
