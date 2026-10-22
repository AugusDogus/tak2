#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
extern GP(char) lbl_8040572C;              // camera
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_801D5FBC(void*, void*, int);   // script object argument
char* fn_802AB73C(void*, void*, S32*);
void fn_801150F4(void*, const char*, int, int);
}
static inline char* Player0() {
    char* g = lbl_80404F64;
    return 0u < F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script (name, v): fn_801150F4(player 0, name, v, 0). The name is not freed, as in the original.
extern "C" void fn_8001A444(char* a, void* b) {
    int own;
    char* name = fn_802AB73C(a, b, &own);
    int v = fn_802AB650(a, b);
    fn_801150F4(Player0(), name, v, 0);
}
