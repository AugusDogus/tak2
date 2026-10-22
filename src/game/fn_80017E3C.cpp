#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_8040572C;              // camera
extern char* lbl_80404F64;              // game globals
float fn_802AB6B8(void*, void*);
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_8021467C(void*, int);          // camera mode object by id
void fn_80215158(void*, float);         // set blend time
}

// Script (t): set the camera blend time.
extern "C" void fn_80017E3C(char* a, void* b) {
    float t = fn_802AB6B8(a, b);
    fn_80215158(lbl_8040572C, t);
}
