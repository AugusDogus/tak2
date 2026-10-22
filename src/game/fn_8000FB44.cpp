#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_8011B9B8(void*, int, int);
}

// Script (obj, unused float): send event 15 to the obj's +0x5bf8 component.
extern "C" void fn_8000FB44(char* a, void* b) {
    char* o = (char*)fn_802AB650(a, b);
    fn_802AB6B8(a, b);
    if (o) fn_8011B9B8(F(void*, o, 0x5bf8), 15, 0);
}
