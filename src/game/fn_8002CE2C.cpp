#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void* fn_801BB8D8(int);                 // new

}

// Script (object): set flag 2 (+0x2) on the object, or on the calling script when none.
extern "C" void fn_8002CE2C(char* a, void* b) {
    char* o = (char*)fn_802AB650(a, b);
    if (!o) o = a;
    F(unsigned short, o, 0x2) |= 2;
}
