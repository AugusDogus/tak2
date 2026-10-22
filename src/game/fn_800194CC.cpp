#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void fn_8011E288(void*, int);
}

// Script (object): fn_8011E288(object +0x5bfc, 1).
extern "C" void fn_800194CC(char* a, void* b) { fn_8011E288(fn_801D5FBC(a, b, 0) + 0x5bfc, 1); }
