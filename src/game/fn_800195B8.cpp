#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument

}

// Script (object, v): set the actor's +0xf4 record short +0xa to v when the object's +0x5bf8
// component is idle.
extern "C" void Avatar__SetAnim2Action2(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int v = ts_PopInt(a, b);
    int busy = 1;
    if (!F(int, F(char*, o, 0x5bf8), 0x1b8)) busy = 0;
    if (!busy) {
        char* act = F(char*, o, 0x80);
        int has = 1;
        int t1 = 0xf4; if (!F(char*, act, t1)) has = 0;
        if (has) F(short, F(char*, act, 0xf4), 0xa) = v;
    }
}
