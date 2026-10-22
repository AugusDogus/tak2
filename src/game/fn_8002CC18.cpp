#include "port/types.h"
#include "game/widget.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void* fn_801BB8D8(int);                 // new

}

// Script (on): enable/disable the HUD (globals +0x388c).
extern "C" void fn_8002CC18(char* a, void* b) {
    int on = fn_802AB650(a, b) != 0;
    F(Widget*, lbl_80404F64, 0x388c)->SetEnabled(on);
}
