#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);

void fn_8008AA00(char*, char*);
}

// Script (object, name): fn_8008AA00(object, name).
extern "C" void fn_8002BAFC(char* a, void* b) {
    int own = 0;
    char* o = fn_801D5FBC(a, b, 0);
    char* name = fn_802AB73C(a, b, &own);
    fn_8008AA00(o, name);
    if (own && name) delete[] name;
}
