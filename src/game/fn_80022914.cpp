#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

}

// Script (object): push the two-digit number at chars 9..10 of the object's model name.
extern "C" void fn_80022914(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    signed char* s = (signed char*)(F(char*, F(char*, o, 0x80), 0x94) + 0x20);
    fn_802AB564(a, b, (s[9] - '0') * 10 + s[10] - '0');
}
