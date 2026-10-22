#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_801D5FBC(void*, void*, int);   // script object argument

}

// Script (object, yaw): set the object's yaw (+0x36c).
extern "C" void fn_80018CD0(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    F(float, o, 0x36c) = fn_802AB6B8(a, b);
}
