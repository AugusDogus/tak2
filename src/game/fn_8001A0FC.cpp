#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument

}

// Script (object): 1 if the object's +0x210 is above 2.
extern "C" void fn_8001A0FC(char* a, void* b) {
    fn_802AB564(a, b, F(int, fn_801D5FBC(a, b, 0), 0x210) > 2);
}
