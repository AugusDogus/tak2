#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;              // game globals (+0x3dc players, +0x3e4 count)
extern char* gCameraMgr;              // camera
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
char* ts_PopActor(void*, void*, int);   // script object argument
void* fn_800863A8(void*, int);
void* AnimationTable__GetById(void*, int);
void fn_80086118(void*, void*, unsigned short, int);
}
static inline char* Player0() {
    char* g = gWorld;
    return 0u < F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script (object, unused, n, m): fn_80086118(slot 1 of the object, sound n of its actor bank, m, 0).
extern "C" void Avatar__AnimateWeapon(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    ts_PopInt(a, b);
    int n = ts_PopInt(a, b);
    int m = ts_PopInt(a, b);
    void* s = fn_800863A8(o + 0x5c4c, 1);
    fn_80086118(s, AnimationTable__GetById(F(void*, F(char*, o, 0x80), 0x168), n), m, 0);
}
