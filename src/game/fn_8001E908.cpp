#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404E04;   // meters HUD
extern GP(char) lbl_80405778;   // object lists
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);

}

// Script (object): push bit 2 of the object's model flags (+0x80 -> +0x104).
extern "C" void fn_8001E908(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    fn_802AB564(a, b, (F(unsigned, F(char*, o, 0x80), 0x104) >> 2) & 1);
}
