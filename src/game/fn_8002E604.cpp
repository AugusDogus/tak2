#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);

int fn_8013D230(void*);
void fn_80130734(void*);
}
struct Obj { char pad[0x40c]; GP(void) parts[12]; };

// Script (object): in weapon mode 11 with the weapon in state 6, fn_80130734(weapon).
extern "C" void fn_8002E604(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    if (F(int, o, 0x32c) == 0xb) {
        GP(void)* parts = ((Obj*)o)->parts;
        if (fn_8013D230(parts[11]) == 6) fn_80130734(parts[11]);
    }
}
