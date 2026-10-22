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

int fn_80190C20(const char*, const char*);   // strcmp
void fn_801BBA44(void*);                      // delete[]
}

// Script (name): 1 if the caller's model name (+0x80 -> +0x94 -> +0x20) equals name.
extern "C" void fn_8001CFE4(char* a, void* b) {
    int own;
    char* name = fn_802AB73C(a, b, &own);
    int eq = fn_80190C20(F(char*, F(char*, F(char*, a, 0xc8), 0x80), 0x94) + 0x20, name) == 0;
    if (own && name) delete[] name;
    fn_802AB564(a, b, eq);
}
