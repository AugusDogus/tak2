#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
void* Heap_New(int);

extern float lbl_80347154[], lbl_80347158[], lbl_8034715C[];
struct Color { unsigned char r, g, b, a; };
int fn_802A0DD4(int, Color*, int, float, float, float);
void fn_802A4C90(int);
}

// Script (object): start the object's grey glow effect (+0x6748), or restart it.
extern "C" void BolasCreateSwoosh(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    Color c = { 0xb9, 0xb9, 0xb9, 0xff };
    if (F(int, o, 0x6748) == 0) F(int, o, 0x6748) = fn_802A0DD4(2, &c, 0, lbl_80347154[0], lbl_80347158[0], lbl_8034715C[0]);
    else fn_802A4C90(F(int, o, 0x6748));
}
