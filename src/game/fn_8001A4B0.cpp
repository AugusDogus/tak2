#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
extern char* lbl_8040572C;              // camera
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void* fn_800863A8(void*, int);
void* fn_80281F08(void*, int);
void fn_80086118(void*, void*, unsigned short, int);
}
static inline char* Player0() {
    char* g = lbl_80404F64;
    return 0u < F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script (object, unused, n, m): fn_80086118(slot 1 of the object, sound n of its actor bank, m, 0).
extern "C" void fn_8001A4B0(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    fn_802AB650(a, b);
    int n = fn_802AB650(a, b);
    int m = fn_802AB650(a, b);
    void* s = fn_800863A8(o + 0x5c4c, 1);
    fn_80086118(s, fn_80281F08(F(void*, F(char*, o, 0x80), 0x168), n), m, 0);
}
