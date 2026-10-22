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

}

// Script (on): camera +0x84 = (on != 0).
extern "C" void fn_80017E64(char* a, void* b) {
    int on = fn_802AB650(a, b) ? 1 : 0;
    F(int, lbl_8040572C, 0x84) = on;
}
