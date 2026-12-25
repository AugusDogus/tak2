#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument

}

// Script (object, on): object +0x214 = (on != 0).
extern "C" void Avatar__SetNoLedgeHang(char* a, void* b) {
    char* o = ts_PopActor(a, b, 1);
    int on = ts_PopInt(a, b);
    if (o) {
        if (!on) F(int, o, 0x214) = on;
        else F(int, o, 0x214) = 1;
    }
}
