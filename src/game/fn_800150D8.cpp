#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_801D5FBC(void*, void*, int);   // script object argument
float fn_802AB6B8(void*, void*);
int fn_802AB650(void*, void*);
extern float lbl_803466CC[], lbl_803466D0[];
char* fn_802AB73C(void*, void*, S32*);
char* fn_801D5A28(const char*);         // object by name
}

// Script (name): if the named object's +0x640 float is positive, set it to the reset value.
extern "C" void fn_800150D8(char* a, void* b) {
    int own;
    char* name = fn_802AB73C(a, b, &own);
    char* o = fn_801D5A28(name);
    if (o && F(float, o, 0x640) > lbl_803466CC[0]) F(float, o, 0x640) = lbl_803466D0[0];
    if (own && name) delete[] name;
}
