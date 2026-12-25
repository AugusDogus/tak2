#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);

void fn_8008AA00(char*, char*);
}

// Script (object, name): fn_8008AA00(object, name).
extern "C" void Exploder__SetupPieces(char* a, void* b) {
    int own = 0;
    char* o = ts_PopActor(a, b, 0);
    char* name = ts_PopString(a, b, &own);
    fn_8008AA00(o, name);
    if (own && name) delete[] name;
}
