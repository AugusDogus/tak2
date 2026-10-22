#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_8040572C;              // camera
extern GP(char) lbl_80404F64;              // game globals
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument
char* fn_8021467C(void*, int);          // camera mode object by id

}

// Script (object): store the object in the globals (+0x34d4).
extern "C" void fn_80017E9C(char* a, void* b) {
    F(char*, lbl_80404F64, 0x34d4) = fn_801D5FBC(a, b, 0);
}
