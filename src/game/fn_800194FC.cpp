#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
void fn_8011E308(void*, int);
}

// Script (object): fn_8011E308(object +0x5bfc, 1).
extern "C" void Avatar__HideWeapon(char* a, void* b) { fn_8011E308(ts_PopActor(a, b, 0) + 0x5bfc, 1); }
