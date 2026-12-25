#include "port/types.h"
#include "game/widget.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void* Heap_New(int);                 // new

}

// Script (on): enable/disable the HUD (globals +0x388c).
extern "C" void Hud__ForceShowHealth(char* a, void* b) {
    int on = ts_PopInt(a, b) != 0;
    F(Widget*, gWorld, 0x388c)->SetEnabled(on);
}
