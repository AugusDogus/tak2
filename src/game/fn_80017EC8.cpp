#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_8040572C;              // camera
extern char* lbl_80404F64;              // game globals
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument
char* fn_8021467C(void*, int);          // camera mode object by id
void fn_80103000(void*, int);
}

// Script: fn_80103000(camera mode 0xd, 4) and clear camera +0x84.
extern "C" void fn_80017EC8(void) {
    fn_80103000(fn_8021467C(lbl_8040572C + 0x70, 0xd), 4);
    F(int, lbl_8040572C, 0x84) = 0;
}
