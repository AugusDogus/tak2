#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
void* fn_801BB8D8(int);

extern float lbl_80347154[], lbl_80347158[], lbl_8034715C[];
struct Color { unsigned char r, g, b, a; };
int fn_802A0DD4(int, Color*, int, float, float, float);
void fn_802A4C90(int);
}

// Script (object): start the object's grey glow effect (+0x6748), or restart it.
extern "C" void fn_80024434(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    Color c = { 0xb9, 0xb9, 0xb9, 0xff };
    if (F(int, o, 0x6748) == 0) F(int, o, 0x6748) = fn_802A0DD4(2, &c, 0, lbl_80347154[0], lbl_80347158[0], lbl_8034715C[0]);
    else fn_802A4C90(F(int, o, 0x6748));
}
