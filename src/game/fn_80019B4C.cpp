#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
void fn_8011B2A8(void*, float);
}

struct Clip { S32 a, b; F32 len; };

// Script (object): fn_8011B2A8(component, length of its current clip).
extern "C" void Avatar__DeductJujuMana(char* a, void* b) {
    char* c = F(char*, ts_PopActor(a, b, 0), 0x5bf8);
    fn_8011B2A8(c, F(Clip*, c, 0x1a8)[F(int, c, 0x1c8)].len);
}
