#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);

void Script__SetStringVariable(void*, int, const char*, void*);
}

// Script (object, name): Script__SetStringVariable(script, 3, name, object + 0x1d8) with script flag 2 set
// temporarily.
extern "C" void Simple__GetModelName(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int own = 0;
    char* name = ts_PopString(a, b, &own);
    unsigned char fl = F(unsigned char, F(char*, a, 0xfc), 4);
    F(unsigned char, F(char*, a, 0xfc), 4) |= 2;
    Script__SetStringVariable(a, 3, name, o + 0x1d8);
    F(unsigned char, F(char*, a, 0xfc), 4) = fl;
}
