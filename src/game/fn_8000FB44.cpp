#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
int fn_8011B9B8(void*, int, int);
}

// Script (obj, unused float): send event 15 to the obj's +0x5bf8 component.
extern "C" void AlchemyAnimal__GiveAlchemyAmount(char* a, void* b) {
    char* o = (char*)ts_PopInt(a, b);
    ts_PopFloat(a, b);
    if (o) fn_8011B9B8(F(void*, o, 0x5bf8), 15, 0);
}
