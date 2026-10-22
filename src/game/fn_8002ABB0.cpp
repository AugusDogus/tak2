#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_8040572C;              // cameras (0xe0 bytes each)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
char* fn_8021467C(void*, int);           // camera mode object by id

void fn_801D5974(void*, const char*, int);
}

// Script (object, name): fn_801D5974(object model, name, 0).
extern "C" void fn_8002ABB0(char* a, void* b) {
    int own = 0;
    char* o = fn_801D5FBC(a, b, 0);
    char* name = fn_802AB73C(a, b, &own);
    fn_801D5974(F(void*, o, 0x80), name, 0);
}
