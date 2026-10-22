#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void* fn_801BB8D8(int);                 // new
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
extern LevelInfo lbl_80399440[];

void* fn_800EEC68(void*, int);
}

// Script (on): push a new 0x1c-byte HUD element (fn_800EEC68).
extern "C" void fn_8001F54C(char* a, void* b) {
    int on = fn_802AB650(a, b) != 0;
    fn_802AB564(a, b, (int)fn_800EEC68(fn_801BB8D8(0x1c), on));
}
