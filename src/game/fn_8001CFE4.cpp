#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gGame;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);

int strcasecmp(const char*, const char*);   // strcmp
void Heap_DeleteArray(void*);                      // delete[]
}

// Script (name): 1 if the caller's model name (+0x80 -> +0x94 -> +0x20) equals name.
extern "C" void Env__IsThisMyName(char* a, void* b) {
    int own;
    char* name = ts_PopString(a, b, &own);
    int eq = strcasecmp(F(char*, F(char*, F(char*, a, 0xc8), 0x80), 0x94) + 0x20, name) == 0;
    if (own && name) delete[] name;
    ts_PushInt(a, b, eq);
}
