#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
extern GP(char) lbl_80405778;
extern S32 lbl_803A150C[];   // player colours
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
void* fn_801BB8D8(int);                 // new
int fn_8018E650(char*, const char*, ...);     // sprintf

int fn_80190C20(const char*, const char*);   // strcmp
}

// Script (object, name): 1 if the object's model name equals name.
extern "C" void fn_8001FC58(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int own = 1;
    char* name = fn_802AB73C(a, b, &own);
    fn_802AB564(a, b, fn_80190C20(name, F(char*, F(char*, o, 0x80), 0x94) + 0x20) == 0);
}
