#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);

void fn_8008AA60(char*, char*, char*);
}

// Script (object, name1, name2): fn_8008AA60(object, name1, name2).
extern "C" void fn_8002BB78(char* a, void* b) {
    int own1 = 0;
    int own2 = 0;
    char* o = fn_801D5FBC(a, b, 0);
    char* n1 = fn_802AB73C(a, b, &own1);
    char* n2 = fn_802AB73C(a, b, &own2);
    fn_8008AA60(o, n1, n2);
    if (own1 && n1) delete[] n1;
    if (own2 && n2) delete[] n2;
}
