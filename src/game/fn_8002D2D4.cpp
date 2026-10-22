#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);

void fn_802AB9CC(void*, int, const char*, void*);
}

// Script (object, name): fn_802AB9CC(script, 3, name, object + 0x1d8) with script flag 2 set
// temporarily.
extern "C" void fn_8002D2D4(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int own = 0;
    char* name = fn_802AB73C(a, b, &own);
    unsigned char fl = F(unsigned char, F(char*, a, 0xfc), 4);
    F(unsigned char, F(char*, a, 0xfc), 4) |= 2;
    fn_802AB9CC(a, 3, name, o + 0x1d8);
    F(unsigned char, F(char*, a, 0xfc), 4) = fl;
}
