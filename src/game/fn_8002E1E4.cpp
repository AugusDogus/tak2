#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);

void fn_801195CC(char*);
void fn_801196B0(char*);
void fn_80119740(char*);
}
static inline char* Player0() {
    char* g = lbl_80404F64;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script: form-specific player reset for forms 2, 4 and 8.
extern "C" void fn_8002E1E4(void) {
    char* p = Player0();
    switch (F(int, lbl_80404EDC, 0x54b8)) {
    case 0: break;
    case 2: fn_801195CC(p); break;
    case 4: fn_801196B0(p); break;
    case 8: fn_80119740(p); break;
    }
}
