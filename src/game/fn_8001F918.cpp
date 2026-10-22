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

extern F32 lbl_80346A30[];
void* fn_800F0158(void*, int, int, unsigned, float);
}

// Script (player): push a new 0x18-byte label for the player (fn_800F0158).
extern "C" void fn_8001F918(char* a, void* b) {
    int i = fn_802AB650(a, b);
    fn_802AB564(a, b, (int)fn_800F0158(fn_801BB8D8(0x18), 0x140, i * 0xf0 + 0x78, 0xff2020ff, lbl_80346A30[0]));
}
