#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void* fn_801BB8D8(int);                 // new

void* fn_800F1964(void*);   // ctor
}

// Script: push a new 0x70-byte object (fn_800F1964).
extern "C" void fn_8001EA50(char* a, void* b) {
    fn_802AB564(a, b, (int)fn_800F1964(fn_801BB8D8(0x70)));
}
