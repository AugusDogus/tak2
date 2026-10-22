#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

}

// Script (-): push 1.
extern "C" void fn_80022790(char* a, void* b) {
    fn_802AB650(a, b);
    fn_802AB564(a, b, 1);
}
