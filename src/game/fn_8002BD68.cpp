#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, int*);

}

// Script (object, v): +0x728 = (v == 1); mark dirty (+0x7b4); when set, clear flag 0x400.
extern "C" void Exploder__SetProjectileBreaks(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int on = ts_PopInt(a, b) == 1;
    F(int, o, 0x7b4) = 1;
    F(int, o, 0x728) = on;
    if (on) F(unsigned, o, 0x10) &= ~0x400;
}
