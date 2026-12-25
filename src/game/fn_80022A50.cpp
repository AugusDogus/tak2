#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

void fn_8016BA98(void*);
void fn_80176698(void*);
}

// Script (object): fn_8016BA98 and fn_80176698 on the object's component at +0x444.
extern "C" void DinkyBoardingGames__ResetBoard(char* a, void* b) {
    char* c = ts_PopActor(a, b, 0) + 0x444;
    fn_8016BA98(c);
    fn_80176698(c);
}
