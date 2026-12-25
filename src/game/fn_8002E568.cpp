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

// Script: 1 in levels 13..22 and 48, and in level 23 unless lbl_80404E08 is set.
extern "C" void Avatar__IsDreamShaker(char* a, void* b) {
    int r;
    switch (F(int, F(char*, gWorld, 0x3a0), 0x4)) {
    case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22:
    case 48:
        r = 1;
        break;
    case 23:
        r = lbl_80404E08 == 0;
        break;
    default:
        r = 0;
        break;
    }
    ts_PushInt(a, b, r);
}
