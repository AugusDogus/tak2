#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;
extern char* lbl_80404E04;   // meters HUD
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

void fn_800F1444(char*);
}
static inline char* Player0() {
    char* g = lbl_80404F64;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script: update the meters HUD with the player's health fraction.
extern "C" void fn_8001E218(void) {
    char* h = lbl_80404E04;
    if (h) {
        char* p = Player0();
        F(float, h, 0x24) = F(float, p, 0x21c) / F(float, p, 0x220);
        fn_800F1444(h);
    }
}
