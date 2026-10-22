#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
char* fn_802AB73C(void*, void*, S32*);
int fn_8011B068(void*, const char*);
}

// Script (object, name, unused int): fn_8011B068(object +0x5bf8, name). The name is not freed,
// as in the original.
extern "C" void fn_80019768(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int own;
    char* name = fn_802AB73C(a, b, &own);
    fn_802AB650(a, b);
    fn_802AB564(a, b, fn_8011B068(F(void*, o, 0x5bf8), name));
}
