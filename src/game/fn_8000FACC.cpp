#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* ts_PopString(void*, void*, S32*);
int strcmp(const char*, const char*);   // strcmp
void ts_PushInt(void*, void*, int);
}

// Script: 1 if the caller's name (+0x1d8) equals arg0.
extern "C" void AlchemyAnimal_IsThisMyModelName(char* a, void* b) {
    int own;
    char* name = ts_PopString(a, b, &own);
    int same = strcmp(name, F(char*, a, 0xc8) + 0x1d8) == 0;
    if (own && name) delete[] name;
    ts_PushInt(a, b, same);
}
