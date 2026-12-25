#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);

void fn_8008AA60(char*, char*, char*);
}

// Script (object, name1, name2): fn_8008AA60(object, name1, name2).
extern "C" void Exploder__SetupParticles(char* a, void* b) {
    int own1 = 0;
    int own2 = 0;
    char* o = ts_PopActor(a, b, 0);
    char* n1 = ts_PopString(a, b, &own1);
    char* n2 = ts_PopString(a, b, &own2);
    fn_8008AA60(o, n1, n2);
    if (own1 && n1) delete[] n1;
    if (own2 && n2) delete[] n2;
}
