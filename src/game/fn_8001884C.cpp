#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;              // game globals (+0x3dc players, +0x3e4 count)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument
void fn_8011BDD8(void*, int);
}

// Script (object, on): fn_8011BDD8(object +0x5bf8, on != 0) unless that component is in state 1/2.
extern "C" void Avatar__RemoveHandItem(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int on = ts_PopInt(a, b);
    char* c = F(char*, o, 0x5bf8);
    int st = F(int, c, 0x1b0);
    if (st == 2) {
    } else if (st == 1) {
    } else {
        fn_8011BDD8(c, on ? 1 : 0);
    }
}
