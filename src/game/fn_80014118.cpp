#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_800863A8(void*, int);
void ts_PushInt(void*, void*, int);
}

// Script: 1 if fn_800863A8(caller +0x5cc, 1) is set.
extern "C" void Fighter__WeaponSelected(char* a, void* b) {
    ts_PushInt(a, b, fn_800863A8(F(char*, a, 0xc8) + 0x5cc, 1) ? 1 : 0);
}
