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

// Script (object, other): object field 0x544 = other's field 0x80 (model).
extern "C" void CheckPoint__SetDestination(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    F(int, o, 0x544) = F(int, ts_PopActor(a, b, 0), 0x80);
}
