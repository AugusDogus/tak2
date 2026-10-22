#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

extern F32 lbl_803472E0[];
int fn_8012A3F8(void*);
char* fn_8012A244(void*);
}
struct Obj { char pad[0x40c]; GP(void) parts[5]; };
static inline char* Player0() {
    char* g = lbl_80404F64;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script: push the player's current weapon value (+0x684) when in weapon mode 4, else default.
extern "C" void fn_80027E10(char* a, void* b) {
    char* p = Player0();
    float f = lbl_803472E0[0];
    if (F(int, p, 0x32c) == 4) {
        GP(void)* parts = ((Obj*)p)->parts;
        if (fn_8012A3F8(parts[4]) == 2) f = F(float, fn_8012A244(parts[F(int, p, 0x32c)]), 0x684);
    }
    fn_802AB5A4(a, b, f);
}
