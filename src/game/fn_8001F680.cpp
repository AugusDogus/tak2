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

extern F32 lbl_8040641C[2];
}

// Script (i, v): script float register i = v.
extern "C" void fn_8001F680(char* a, void* b) {
    int i = fn_802AB650(a, b);
    lbl_8040641C[i] = fn_802AB6B8(a, b);
}
