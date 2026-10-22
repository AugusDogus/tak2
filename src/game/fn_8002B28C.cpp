#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_8040572C;              // cameras (0xe0 bytes each)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
char* fn_8021467C(void*, int);           // camera mode object by id

void fn_800DF0F4(char*, char*);
}

// Script (object, -): fn_800DF0F4(object, caller).
extern "C" void fn_8002B28C(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    fn_802AB650(a, b);
    fn_800DF0F4(o, F(char*, a, 0xc8));
}
