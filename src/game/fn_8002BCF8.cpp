#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, int*);

}

// Script (object, v): +0x724 = (v == 1); mark dirty (+0x7b4); when set, clear flag 0x400.
extern "C" void fn_8002BCF8(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int on = fn_802AB650(a, b) == 1;
    F(int, o, 0x7b4) = 1;
    F(int, o, 0x724) = on;
    if (on) F(unsigned, o, 0x10) &= ~0x400;
}
