#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);

}

// Script (object): store the object in the caller's field 0x7a8.
extern "C" void fn_8001D068(char* a, void* b) {
    F(char*, F(char*, a, 0xc8), 0x7a8) = fn_801D5FBC(a, b, 0);
}
